package lb1;

import static java.nio.charset.StandardCharsets.UTF_8;

import java.awt.*;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import javax.swing.*;
import javax.swing.event.HyperlinkEvent;
import javax.swing.text.*;

import docking.ActionContext;
import docking.WindowPosition;
import docking.action.DockingAction;
import docking.action.ToolBarData;
import docking.widgets.label.GDLabel;
import generic.theme.GColor;
import generic.theme.GThemeDefaults.Colors;
import generic.theme.Gui;
import ghidra.app.services.GoToService;
import ghidra.framework.plugintool.ComponentProviderAdapter;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.*;
import ghidra.util.HTMLUtilities;
import resources.Icons;

/** The panel beside the listing: what is at the cursor, and its code in src/. */
final class Lb1SourceProvider extends ComponentProviderAdapter {
	private static final int MAX_USERS = 20;
	private static final int MAX_USED_BYTES = 256;

	private static final Pattern NEXT_FUNCTION =
		Pattern.compile("//\\s*(FUNCTION|STUB):\\s*LEGOBATMAN\\b", Pattern.CASE_INSENSITIVE);
	private static final Pattern TOKEN = Pattern.compile(
		"(?<comment>//[^\n]*|/\\*(?s:.*?)\\*/)" +
			"|(?<string>\"(?:\\\\.|[^\"\\\\\n])*\"|'(?:\\\\.|[^'\\\\\n])*')" +
			"|(?<keyword>\\b(?:auto|bool|break|case|char|class|const|const_cast|continue|default" +
			"|delete|do|double|dynamic_cast|else|enum|extern|false|float|for|friend|goto|if|inline" +
			"|int|long|namespace|new|operator|private|protected|public|register|reinterpret_cast" +
			"|return|short|signed|sizeof|static|static_cast|struct|switch|template|this|throw|true" +
			"|try|catch|typedef|union|unsigned|using|virtual|void|volatile|while|__cdecl" +
			"|__fastcall|__stdcall|__thiscall|__inline|__forceinline|__declspec)\\b)" +
			"|(?<number>\\b(?:0[xX][0-9a-fA-F]+|\\d+(?:\\.\\d*)?(?:[eE][-+]?\\d+)?)[uUlLfF]*\\b)");

	private final Lb1MatchPlugin plugin;
	private final JPanel panel = new JPanel(new BorderLayout());
	private final GDLabel badge = new GDLabel();
	private final JTextArea info = new JTextArea();
	private final JEditorPane users = new JEditorPane("text/html", "");
	private final JTextPane code = new JTextPane() {
		@Override
		public boolean getScrollableTracksViewportWidth() {
			// no wrapping: as wide as the longest line, but fill the view
			return getUI().getPreferredSize(this).width <= getParent().getWidth();
		}
	};

	private Program program;
	private Address address;
	/** The run "Next not matched" last went to. */
	private Lb1Status.Run jumped;

	Lb1SourceProvider(Lb1MatchPlugin plugin) {
		super(plugin.getTool(), "LB1 Source", plugin.getName());
		this.plugin = plugin;

		badge.setOpaque(true);
		badge.setFont(badge.getFont().deriveFont(Font.BOLD, badge.getFont().getSize2D() * 1.5f));
		badge.setBorder(BorderFactory.createEmptyBorder(4, 6, 4, 6));
		badge.setAlignmentX(Component.LEFT_ALIGNMENT);
		info.setEditable(false);
		info.setOpaque(false);
		info.setBorder(BorderFactory.createEmptyBorder(4, 6, 4, 6));
		info.setAlignmentX(Component.LEFT_ALIGNMENT);
		users.setEditable(false);
		users.setOpaque(false);
		users.putClientProperty(JEditorPane.HONOR_DISPLAY_PROPERTIES, true);
		users.setBorder(BorderFactory.createEmptyBorder(0, 6, 4, 6));
		users.setAlignmentX(Component.LEFT_ALIGNMENT);
		users.addHyperlinkListener(e -> {
			if (e.getEventType() == HyperlinkEvent.EventType.ACTIVATED) {
				goTo(Long.parseLong(e.getDescription(), 16));
			}
		});
		badge.setMaximumSize(new Dimension(Integer.MAX_VALUE, badge.getPreferredSize().height * 3));

		Box top = Box.createVerticalBox();
		top.add(badge);
		top.add(info);
		top.add(users);

		code.setEditable(false);
		// a read-only pane is greyed out by default
		code.setForeground(Colors.FOREGROUND);
		code.setBackground(Colors.BACKGROUND);
		Gui.registerFont(code, "font.monospaced");
		code.addMouseListener(new MouseAdapter() {
			@Override
			public void mouseClicked(MouseEvent e) {
				if (e.getClickCount() == 2 && SwingUtilities.isLeftMouseButton(e)) {
					follow(code.viewToModel2D(e.getPoint()));
				}
			}
		});

		panel.add(top, BorderLayout.NORTH);
		panel.add(new JScrollPane(code), BorderLayout.CENTER);
		panel.setPreferredSize(new Dimension(600, 600));

		DockingAction next = new DockingAction("Next not matched", plugin.getName()) {
			@Override
			public void actionPerformed(ActionContext context) {
				nextOpen();
			}
		};
		next.setToolBarData(new ToolBarData(Icons.DOWN_ICON));
		next.setDescription("Next of this kind that is not matched");
		addLocalAction(next);
		DockingAction refresh = new DockingAction("Refresh from src/", plugin.getName()) {
			@Override
			public void actionPerformed(ActionContext context) {
				plugin.refresh();
			}
		};
		refresh.setToolBarData(new ToolBarData(Icons.REFRESH_ICON));
		refresh.setDescription("Compile src/ and read the statuses again");
		addLocalAction(refresh);

		setDefaultWindowPosition(WindowPosition.RIGHT);
		addToTool();
		show(null, null);
	}

	@Override
	public JComponent getComponent() {
		return panel;
	}

	private void goTo(long to) {
		getTool().getService(GoToService.class)
				.goTo(program.getAddressFactory().getDefaultAddressSpace().getAddress(to));
	}

	private void nextOpen() {
		if (address == null) {
			return;
		}
		// the cursor lands on the start of the data item the run begins in, which may
		// be in an earlier run: carry on from the run, not from the cursor
		long from = address.getOffset();
		if (jumped != null) {
			CodeUnit unit = program.getListing().getCodeUnitContaining(address);
			if (unit != null && unit.contains(address.getNewAddress(jumped.start()))) {
				from = jumped.start();
			}
		}
		jumped = Lb1Status.current.nextOpen(from);
		if (jumped == null) {
			plugin.getTool().setStatusInfo("LB1: nothing of this kind is left to match");
		}
		else {
			goTo(jumped.start());
		}
	}

	private void follow(int offset) {
		if (program == null || offset < 0) {
			return;
		}
		String text;
		try {
			text = code.getDocument().getText(0, code.getDocument().getLength());
		}
		catch (BadLocationException e) {
			throw new AssertionError(e);
		}
		int from = offset;
		int to = offset;
		while (from > 0 && isNamePart(text.charAt(from - 1))) {
			from--;
		}
		while (to < text.length() && isNamePart(text.charAt(to))) {
			to++;
		}
		Long found = Lb1Status.current.find(text.substring(from, to));
		if (found != null) {
			goTo(found);
		}
	}

	private static boolean isNamePart(char c) {
		return Character.isLetterOrDigit(c) || c == '_' || c == ':' || c == '~';
	}

	/** Shows the same place again, after the status changed. */
	void refreshView() {
		show(program, address);
	}

	void show(Program newProgram, Address newAddress) {
		program = newProgram;
		address = newAddress;
		badge.setText(" ");
		badge.setBackground(panel.getBackground());
		info.setText("");
		users.setVisible(false);
		code.setText("");
		if (program == null || address == null) {
			return;
		}
		Lb1Status status = Lb1Status.current;
		if (!status.covers(program)) {
			message("This view is for LEGOBatman.exe (Steam), not " + program.getName());
			return;
		}
		if (!address.isMemoryAddress()) {
			return;
		}
		long at = address.getOffset();
		Lb1Status.Fn fn = status.fnAt(at);
		if (fn != null) {
			header(fn.status(), fn.name(), fn.start(), fn.end() - fn.start(), "game function",
				fn.file());
			showCode(fn.status(), fn.start(), fn.file(), true);
			return;
		}
		Lb1Status.Run run = status.runAt(at);
		if (run == null) {
			return;
		}
		Lb1Status.Name name = status.nameAt(at);
		Listing listing = program.getListing();
		AddressSpace space = address.getAddressSpace();
		if (name == null) {
			// on an element of an array whose size the status does not know
			CodeUnit unit = listing.getCodeUnitContaining(address);
			if (unit != null) {
				name = status.nameAt(unit.getMinAddress().getOffset());
			}
		}
		long start;
		long size;
		if (name != null) {
			header(run.status(), name.name(), name.start(), name.size(), run.kind(), name.file());
			start = name.start();
			size = name.size();
			CodeUnit unit = listing.getCodeUnitContaining(space.getAddress(start));
			if (size == 0 && unit != null) {
				size = unit.getLength();
			}
		}
		else {
			Function function = listing.getFunctionContaining(address);
			CodeUnit unit = listing.getCodeUnitContaining(address);
			Symbol symbol = unit == null ? null
					: program.getSymbolTable().getPrimarySymbol(unit.getMinAddress());
			String called = "";
			if (function != null) {
				called = function.getName(true);
				start = function.getEntryPoint().getOffset();
				size = function.getBody().getNumAddresses();
			}
			else if (symbol != null) {
				called = symbol.getName(true);
				start = unit.getMinAddress().getOffset();
				size = unit.getLength();
			}
			else {
				start = run.start();
				size = run.end() - run.start();
			}
			header(run.status(), called, start, size, run.kind(), "-");
		}
		MemoryBlock block = program.getMemory().getBlock(address);
		if (block == null || !block.isExecute()) {
			showUsers(status, space.getAddress(start), Math.max(size, 1));
		}
		showCode(run.status(), start, name == null ? "-" : name.file(), false);
	}

	private void header(String status, String name, long start, long size, String kind,
			String file) {
		badge.setText(status.toUpperCase(Locale.ROOT));
		if (!status.equals("none")) {
			badge.setBackground(Lb1Status.colour(status));
		}
		info.setText((name.isEmpty() ? "" : name + "\n") +
			String.format("0x%08x, %s%n%s", start,
				size == 0 ? "size unknown" : String.format("%,d bytes", size), kind) +
			(file.equals("-") ? "" : "\n" + file));
		info.setCaretPosition(0);
	}

	/** The functions that refer to the data at [start, start + size). */
	private void showUsers(Lb1Status status, Address start, long size) {
		ReferenceManager references = program.getReferenceManager();
		AddressSet item = new AddressSet(start, start.add(Math.min(size, MAX_USED_BYTES) - 1));
		Map<Long, String> found = new LinkedHashMap<>();
		for (Address to : references.getReferenceDestinationIterator(item, true)) {
			for (Reference reference : references.getReferencesTo(to)) {
				Address from = reference.getFromAddress();
				if (!from.isMemoryAddress() || found.size() == MAX_USERS) {
					continue;
				}
				Lb1Status.Fn fn = status.fnAt(from.getOffset());
				if (fn != null) {
					found.put(fn.start(), fn.name() + " (" + fn.status() + ")");
					continue;
				}
				Function function = program.getFunctionManager().getFunctionContaining(from);
				if (function != null) {
					long entry = function.getEntryPoint().getOffset();
					Lb1Status.Run run = status.runAt(entry);
					found.put(entry, function.getName(true) +
						(run == null ? "" : " (" + run.status() + ")"));
				}
			}
		}
		if (found.isEmpty()) {
			return;
		}
		StringBuilder html = new StringBuilder("<html>used by:");
		// with the address: a static helper has a copy per file, all of one name
		found.forEach((entry, label) -> html.append("<br><a href=\"")
				.append(Long.toHexString(entry))
				.append("\">")
				.append(HTMLUtilities.escapeHTML(label))
				.append(String.format("</a> 0x%06x", entry)));
		users.setText(html.toString());
		users.setVisible(true);
	}

	private void message(String text) {
		code.setText(text);
		code.setCaretPosition(0);
	}

	private void showCode(String status, long start, String file, boolean function) {
		if (file.equals("-")) {
			message(function
					? String.format("No code in src/ yet. Start with: make new FUNC=0x%08x", start)
					: switch (status) {
						case "library" -> "Static library code, not decompiled";
						case "linker" -> "Written by the linker";
						case "matched" -> "Matched, but no // GLOBAL says where in src/";
						default -> "Not in src/";
					});
			return;
		}
		List<String> lines;
		try {
			// read every time: edits since the status was made move lines
			lines = Files.readAllLines(Path.of(System.getProperty("lb1.root"), file), UTF_8);
		}
		catch (IOException e) {
			message("Changed since the last refresh");
			return;
		}
		String text = source(lines, start);
		if (text == null) {
			// a vtable or other compiler table has a file but no annotation
			message(function ? "Changed since the last refresh"
					: "No // GLOBAL marks it. It is built from\n" + file);
			return;
		}
		message(text);
		highlight(text);
	}

	/** The annotated item at start: its comment block and its declaration or body. */
	private static String source(List<String> lines, long start) {
		Pattern mine = Pattern.compile("//\\s*(FUNCTION|STUB|GLOBAL|SYNTHETIC):\\s*LEGOBATMAN" +
			"\\s+0x0*" + Long.toHexString(start) + "\\b", Pattern.CASE_INSENSITIVE);
		int at = -1;
		String kind = null;
		for (int i = 0; i < lines.size() && at < 0; i++) {
			Matcher m = mine.matcher(lines.get(i));
			if (m.find()) {
				at = i;
				kind = m.group(1).toUpperCase(Locale.ROOT);
			}
		}
		if (at < 0) {
			return null;
		}
		int first = at;
		while (first > 0 && isComment(lines.get(first - 1))) {
			first--;
		}
		int body = at;
		while (body < lines.size() && isComment(lines.get(body))) {
			body++;
		}
		int end = kind.equals("SYNTHETIC") ? body : itemEnd(lines, body, kind.equals("GLOBAL"));
		return String.join("\n", lines.subList(first, end));
	}

	private static boolean isComment(String line) {
		return line.strip().startsWith("//");
	}

	/**
	 * The line after the item that starts at line from: a global ends at a ';' outside
	 * braces, a function at the brace that closes its body, or at a ';' before any.
	 */
	private static int itemEnd(List<String> lines, int from, boolean global) {
		int depth = 0;
		boolean braced = false;
		boolean comment = false;
		for (int i = from; i < lines.size(); i++) {
			String line = lines.get(i);
			if (!comment && NEXT_FUNCTION.matcher(line).find()) {
				return i;
			}
			char quote = 0;
			for (int j = 0; j < line.length(); j++) {
				char c = line.charAt(j);
				char next = j + 1 < line.length() ? line.charAt(j + 1) : 0;
				if (comment) {
					if (c == '*' && next == '/') {
						comment = false;
						j++;
					}
				}
				else if (quote != 0) {
					if (c == '\\') {
						j++;
					}
					else if (c == quote) {
						quote = 0;
					}
				}
				else if (c == '/' && next == '/') {
					break;
				}
				else if (c == '/' && next == '*') {
					comment = true;
					j++;
				}
				else if (c == '"' || c == '\'') {
					quote = c;
				}
				else if (c == '{') {
					depth++;
					braced = true;
				}
				else if (c == '}') {
					if (--depth == 0 && !global) {
						return i + 1;
					}
				}
				else if (c == ';' && depth == 0 && (global || !braced)) {
					return i + 1;
				}
			}
		}
		return lines.size();
	}

	private void highlight(String text) {
		StyledDocument document = code.getStyledDocument();
		Map<String, AttributeSet> styles = new HashMap<>();
		for (String group : List.of("comment", "string", "keyword", "number")) {
			SimpleAttributeSet style = new SimpleAttributeSet();
			StyleConstants.setForeground(style, new GColor("color.lb1.source." + group));
			styles.put(group, style);
		}
		Matcher m = TOKEN.matcher(text);
		while (m.find()) {
			for (var style : styles.entrySet()) {
				if (m.group(style.getKey()) != null) {
					document.setCharacterAttributes(m.start(), m.end() - m.start(),
						style.getValue(), false);
					break;
				}
			}
		}
	}
}
