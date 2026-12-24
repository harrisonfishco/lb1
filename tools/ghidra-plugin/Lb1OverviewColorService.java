package lb1;

import java.awt.*;
import java.util.*;
import java.util.List;

import javax.swing.Timer;

import docking.action.DockingActionIf;
import generic.theme.GThemeDefaults.Colors;
import ghidra.app.plugin.core.overview.*;
import ghidra.framework.plugintool.PluginTool;
import ghidra.framework.plugintool.util.PluginException;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Program;
import ghidra.util.HelpLocation;
import ghidra.util.Msg;

/**
 * The "LB1 status" overview bar, and how the plugin loads itself: the CodeBrowser's
 * OverviewColorPlugin instantiates every OverviewColorService on the class path, so
 * nobody has to tick Lb1MatchPlugin in File > Configure.
 */
public class Lb1OverviewColorService implements OverviewColorService {
	/** The bars of every window; weak, a closed window's goes with it. */
	private static final Set<OverviewColorComponent> BARS =
		Collections.newSetFromMap(new WeakHashMap<>());

	private Program program;

	/** Draws the bars again, after the status was loaded. */
	static void repaint() {
		BARS.forEach(OverviewColorComponent::refreshAll);
	}

	@Override
	public void initialize(PluginTool tool) {
		// The tool is still restoring its plugins, and adding one then breaks Ghidra's
		// loop over them. A modal dialog, as for opening an archive or a program, runs
		// events from inside such a loop: wait for the window and for no dialog.
		Timer wait = new Timer(100, null);
		wait.addActionListener(event -> {
			if (!tool.isVisible() || Arrays.stream(Window.getWindows())
					.anyMatch(w -> w instanceof Dialog d && d.isModal() && d.isShowing())) {
				return;
			}
			wait.stop();
			if (tool.getManagedPlugins().stream().anyMatch(Lb1MatchPlugin.class::isInstance)) {
				return;
			}
			try {
				tool.addPlugin(Lb1MatchPlugin.class.getName());
			}
			catch (PluginException e) {
				Msg.showError(this, null, "LB1", "cannot add the LB1 plugin", e);
			}
		});
		wait.start();
	}

	@Override
	public String getName() {
		return "LB1 status";
	}

	private Lb1Status.Run runAt(Address a) {
		Lb1Status s = Lb1Status.current;
		// no address: the listing view is empty
		return s == null || program == null || a == null || !a.isMemoryAddress() ||
			!s.covers(program) ? null
				: s.runAt(a.getOffset());
	}

	@Override
	public Color getColor(Address a) {
		Lb1Status.Run r = runAt(a);
		return r == null || r.status().equals("none") ? Colors.BACKGROUND
				: Lb1Status.colour(r.status());
	}

	@Override
	public String getToolTipText(Address a) {
		Lb1Status.Run r = runAt(a);
		return r == null ? "" : r.status() + ": " + r.kind();
	}

	@Override
	public List<DockingActionIf> getActions() {
		return List.of();
	}

	@Override
	public HelpLocation getHelpLocation() {
		return new HelpLocation(OverviewColorPlugin.HELP_TOPIC, OverviewColorPlugin.HELP_TOPIC);
	}

	@Override
	public void setProgram(Program program) {
		this.program = program;
	}

	@Override
	public Program getProgram() {
		return program;
	}

	@Override
	public void setOverviewComponent(OverviewColorComponent component) {
		BARS.add(component);
	}
}
