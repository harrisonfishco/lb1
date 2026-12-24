package lb1;

import static java.nio.charset.StandardCharsets.UTF_8;

import java.io.File;
import java.io.IOException;
import java.util.*;

import ghidra.app.CorePluginPackage;
import ghidra.app.plugin.PluginCategoryNames;
import ghidra.app.plugin.ProgramPlugin;
import ghidra.app.services.*;
import ghidra.framework.plugintool.PluginInfo;
import ghidra.framework.plugintool.PluginTool;
import ghidra.framework.plugintool.util.PluginStatus;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Program;
import ghidra.program.util.ProgramLocation;
import ghidra.util.Msg;
import ghidra.util.Swing;
import ghidra.util.task.Task;
import ghidra.util.task.TaskMonitor;

//@formatter:off
@PluginInfo(
	status = PluginStatus.STABLE,
	packageName = CorePluginPackage.NAME,
	category = PluginCategoryNames.CODE_VIEWER,
	shortDescription = "What src/ matches",
	description = "Colours what lb1's src/ matches in the listing and shows its code (make ghidra).",
	servicesRequired = { MarkerService.class, GoToService.class }
)
//@formatter:on
public class Lb1MatchPlugin extends ProgramPlugin {
	/** The plugins of the open CodeBrowsers, which share one status. */
	private static final Set<Lb1MatchPlugin> OPEN = new HashSet<>();

	private final List<MarkerSet> markers = new ArrayList<>();
	private Program marked;
	private Lb1SourceProvider provider;

	public Lb1MatchPlugin(PluginTool tool) {
		super(tool);
	}

	@Override
	protected void init() {
		try {
			Lb1Status.current = Lb1Status.load();
		}
		catch (IOException e) {
			Msg.showError(this, null, "LB1", "cannot read what src/ matches", e);
			return;
		}
		provider = new Lb1SourceProvider(this);
		provider.setVisible(true);
		OPEN.add(this);
		// added after the tool was restored, so a program may be open already
		ProgramManager manager = tool.getService(ProgramManager.class);
		if (manager != null && manager.getCurrentProgram() != null) {
			colour(manager.getCurrentProgram());
		}
	}

	@Override
	protected void dispose() {
		OPEN.remove(this);
		uncolour();
		if (provider != null) {
			provider.removeFromTool();
		}
	}

	@Override
	protected void programActivated(Program program) {
		if (provider != null) {
			colour(program);
		}
	}

	@Override
	protected void programDeactivated(Program program) {
		uncolour();
		if (provider != null) {
			provider.show(null, null);
		}
	}

	@Override
	protected void locationChanged(ProgramLocation location) {
		if (provider == null) {
			return;
		}
		if (location == null) {
			provider.show(null, null);
		}
		else {
			provider.show(location.getProgram(), location.getAddress());
		}
	}

	private void uncolour() {
		if (marked == null) {
			return;
		}
		MarkerService service = tool.getService(MarkerService.class);
		for (MarkerSet set : markers) {
			service.removeMarker(set, marked);
		}
		markers.clear();
		marked = null;
	}

	private void colour(Program program) {
		uncolour();
		Lb1Status status = Lb1Status.current;
		if (!status.covers(program)) {
			return;
		}
		AddressSpace space = program.getAddressFactory().getDefaultAddressSpace();
		Map<String, AddressSet> sets = new LinkedHashMap<>();
		for (Lb1Status.Run r : status.runs.values()) {
			if (!r.status().equals("none")) {
				sets.computeIfAbsent(r.status(), s -> new AddressSet())
						.add(space.getAddress(r.start()), space.getAddress(r.end() - 1));
			}
		}
		MarkerService service = tool.getService(MarkerService.class);
		sets.forEach((name, addresses) -> {
			// below the change bars, and not in the navigation bar, which .bss would fill
			MarkerSet set = service.createAreaMarker("LB1 " + name, "lb1: " + name, program, -100,
				true, false, true, Lb1Status.colour(name));
			set.add(addresses);
			markers.add(set);
		});
		marked = program;
		long matched =
			status.fns.values().stream().filter(f -> f.status().equals("matched")).count();
		Msg.info(this,
			"LB1: " + matched + " of " + status.fns.size() + " game functions matched");
	}

	/** Runs status.py again and shows what it says now. */
	void refresh() {
		tool.execute(new Task("Compiling src/", false, false, true) {
			@Override
			public void run(TaskMonitor monitor) {
				String root = System.getProperty("lb1.root");
				try {
					Process process = new ProcessBuilder(root + "/tools/ghidra-plugin/status.py",
						System.getProperty("lb1.status")).directory(new File(root))
								.redirectErrorStream(true)
								.start();
					String output = new String(process.getInputStream().readAllBytes(), UTF_8);
					if (process.waitFor() != 0) {
						Msg.showError(this, null, "LB1: refresh failed", output);
						return;
					}
					// status.py goes on without these, and their data turns red
					List<String> skipped = output.lines()
							.filter(line -> line.startsWith("linkstat: skipping"))
							.toList();
					if (!skipped.isEmpty()) {
						Msg.showWarn(this, null, "LB1: not all of src/ compiles",
							String.join("\n", skipped));
					}
					Lb1Status next = Lb1Status.load();
					Swing.runLater(() -> apply(next));
				}
				catch (IOException | InterruptedException e) {
					Msg.showError(this, null, "LB1: refresh failed", e.getMessage(), e);
				}
			}
		});
	}

	private static void apply(Lb1Status next) {
		Lb1Status.current = next;
		OPEN.forEach(Lb1MatchPlugin::redraw);
		Lb1OverviewColorService.repaint();
	}

	private void redraw() {
		ProgramManager manager = tool.getService(ProgramManager.class);
		Program program = manager == null ? null : manager.getCurrentProgram();
		if (program != null) {
			colour(program);
		}
		provider.refreshView();
	}
}
