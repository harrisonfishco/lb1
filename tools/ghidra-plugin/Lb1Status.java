package lb1;

import java.awt.Color;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;

import generic.theme.GColor;
import ghidra.program.model.listing.Program;

/** The file tools/ghidra-plugin/status.py writes, named by -Dlb1.status. */
final class Lb1Status {
	record Run(long start, long end, String status, String kind) {}

	record Fn(long start, long end, String status, String name, String file) {}

	record Name(long start, long size, String name, String file) {}

	/** What the plugin shows now, for the overview bar; null until it is loaded. */
	static Lb1Status current;

	private static final Map<String, Color> COLOURS = new HashMap<>();

	final TreeMap<Long, Run> runs = new TreeMap<>();
	final TreeMap<Long, Fn> fns = new TreeMap<>();
	private final TreeMap<Long, Name> names = new TreeMap<>();
	/** The size of the biggest name. */
	private long widest;
	private String md5;

	/** The colour of a status that has one (all but "none"). */
	static Color colour(String status) {
		return COLOURS.computeIfAbsent(status, s -> new GColor("color.lb1." + s));
	}

	static Lb1Status load() throws IOException {
		String file = System.getProperty("lb1.status");
		if (file == null) {
			throw new IOException("lb1.status is not set: start Ghidra with make ghidra");
		}
		Lb1Status s = new Lb1Status();
		for (String line : Files.readAllLines(Path.of(file))) {
			String[] f = line.split("\t", -1);
			switch (f[0]) {
				case "X" -> s.md5 = f[1];
				case "R" -> s.runs.put(hex(f[1]), new Run(hex(f[1]), hex(f[2]), f[3], f[4]));
				case "F" -> s.fns.put(hex(f[1]), new Fn(hex(f[1]), hex(f[2]), f[3], f[4], f[5]));
				case "N" -> s.names.put(hex(f[1]),
					new Name(hex(f[1]), Long.parseLong(f[2]), f[3], f[4]));
				default -> throw new IOException(file + ": unknown row " + line);
			}
		}
		s.widest = s.names.values().stream().mapToLong(Name::size).max().orElse(0);
		return s;
	}

	private static long hex(String s) {
		return Long.parseLong(s, 16);
	}

	Run runAt(long a) {
		var e = runs.floorEntry(a);
		return e != null && a < e.getValue().end() ? e.getValue() : null;
	}

	Fn fnAt(long a) {
		var e = fns.floorEntry(a);
		return e != null && a < e.getValue().end() ? e.getValue() : null;
	}

	/** The global that starts at a or, of those around it, the one that starts last. */
	Name nameAt(long a) {
		// not only the nearest: a name inside a bigger one does not end it
		for (Name n : names.subMap(a - widest, true, a, true).descendingMap().values()) {
			if (a == n.start() || a < n.start() + n.size()) {
				return n;
			}
		}
		return null;
	}

	/** The address of the only function or global called name, or null. */
	Long find(String name) {
		Long found = null;
		int count = 0;
		for (Fn f : fns.values()) {
			if (called(f.name(), name)) {
				found = f.start();
				count++;
			}
		}
		for (Name n : names.values()) {
			if (called(n.name(), name)) {
				found = n.start();
				count++;
			}
		}
		return count == 1 ? found : null;
	}

	private static boolean called(String full, String name) {
		int i = full.lastIndexOf("::");
		return full.equals(name) || i >= 0 && full.substring(i + 2).equals(name);
	}

	/** The next run after the one at from, of its kind, that is not matched. */
	Run nextOpen(long from) {
		Run at = runAt(from);
		if (at == null) {
			return null;
		}
		for (var part : List.of(runs.tailMap(at.start(), false), runs.headMap(at.start(), true))) {
			for (Run r : part.values()) {
				if ((r.status().equals("stub") || r.status().equals("unmatched")) &&
					r.kind().equals(at.kind())) {
					return r;
				}
			}
		}
		return null;
	}

	boolean covers(Program p) {
		return md5.equals(p.getExecutableMD5());
	}
}
