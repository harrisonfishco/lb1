// LB1 progress site. Draws everything from data.json (tools/progress.py
// --write), except the city, which needs none of it. D3 lays out and zooms the
// two maps and the chart. The map idea is saga's (https://opensaga.dev/progress/).
(async function () {
  "use strict";
  const $ = (s, el = document) => el.querySelector(s);
  const $$ = (s, el = document) => [...el.querySelectorAll(s)];
  const calm = matchMedia("(prefers-reduced-motion: reduce)").matches;
  const num = d3.format(",");
  const hex = a => "0x" + a.toString(16).padStart(8, "0");
  const esc = s => String(s).replace(/[&<>"]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
  const css = v => getComputedStyle(document.documentElement).getPropertyValue(v).trim();
  // dates as the visitor's own browser writes them, in their time zone
  const when = (t, opt) => new Date(t * 1000).toLocaleString(undefined, opt);
  const kb = b => b >= 1048576 ? (b / 1048576).toFixed(2) + " MB" : b >= 10240 ? Math.round(b / 1024) + " KB" : num(b) + " B";
  // rounded down, so 100 means nothing is left
  const down = (x, d = 0) => (Math.floor(x * 10 ** d) / 10 ** d).toFixed(d);
  const move = (el, keys, opt) => { if (!calm) el.animate(keys, opt); };
  const EASE = "cubic-bezier(.16, 1, .3, 1)";
  // counts el up from 0 to `to`, slowing down as it gets there
  const count = (el, to, ms, fmt, delay = 0) => {
    if (calm) return;
    let t0;
    const step = now => {
      t0 ??= now + delay;
      const u = Math.min(1, Math.max(0, (now - t0) / ms));
      el.textContent = fmt(to * (1 - (1 - u) ** 4));
      if (u < 1) requestAnimationFrame(step);
    };
    requestAnimationFrame(step);
  };

  scene(); // now, not after data.json: the city is on screen while that downloads

  let D;
  try {
    D = await (await window.dataReq).json(); // index.html asked for it
  } catch (e) {
    $("main").innerHTML = '<p class="err">Could not load data.json. Build the site with <code>make progress</code> and serve <code>build/site</code>.</p>';
    return;
  }

  // --- the data ----------------------------------------------------------------
  const GH = "https://github.com/" + (D.repo || "opensagadev/lb1");
  const REF = D.sha || "main";
  const NOTES = "https://github.com/opensagadev/decomp-tools/blob/main/notes/";  // the compiler notes the games share
  const U = D.units || [];
  const unitName = v => v == null ? null : typeof v === "string" ? v : U[v];
  // the area of each unit; a function with no file and no home is in the last one
  const AREA = D.areas || [], unitArea = [];
  AREA.forEach((r, i) => r[7].forEach(u => unitArea[u] = i));
  const F = D.functions.map(r => ({
    a: r[0], s: r[1], st: r[2], name: r[3] || null, file: unitName(r[4]), saga: r[5] || null, how: r[6] || null,
    fz: r[7] != null ? r[7] : null, blk: r[8] || null, home: unitName(r[9]), stale: !!r[10],
    area: unitArea[r[4] != null ? r[4] : r[9]] ?? AREA.length - 1,
  }));
  const byAddr = new Map(F.map(f => [f.a, f]));
  const made = Date.parse(D.generated) / 1000;
  const fnHash = /^#0x[0-9a-f]{4,8}$/i; // a link to one address
  const short = f => f.data ? f.name || f.kind.what : f.name ? f.name.split("(")[0].trim().split(/\s+/).pop().replace(/^[*&]+/, "") : "FUN_" + f.a.toString(16).padStart(8, "0");
  const STATE = { m: "matched", s: "stub", n: "to do, named", u: "to do", l: "library code" };
  const BLK = new Map((D.blockers || []).map(b => [b[0], { label: b[1], card: b[2] }]));
  const pctOf = f => f.st === "m" ? 100 : f.st === "s" ? f.fz : f.st === "l" ? null : 0;

  // every game function belongs to a unit: its file, the file or directory its
  // neighbours are in, or nowhere yet. Library code (the CRT) is in none.
  const units = [], unitBy = new Map(), libs = [], libBy = new Map();
  for (const f of F) {
    if (f.st === "l") continue;
    let key = (f.file || f.home || "unplaced/").replace(/^src\//, "");
    if (key.endsWith("/")) key += "(not placed yet)";
    let u = unitBy.get(key);
    if (!u) {
      const lib = key.split("/")[0];
      let l = libBy.get(lib);
      if (!l) libBy.set(lib, l = { name: lib, units: [], bytes: 0, mb: 0, sb: 0, nf: 0, nm: 0 }), libs.push(l);
      u = { key, lib: l, label: key.slice(lib.length + 1), fns: [], bytes: 0, mb: 0, sb: 0, on: true, guess: !f.file };
      unitBy.set(key, u); units.push(u); l.units.push(u);
    }
    f.u = u; u.fns.push(f); u.bytes += f.s; u.lib.bytes += f.s; u.lib.nf++;
    if (f.file) u.guess = false;
    if (f.st === "m") u.mb += f.s, u.lib.mb += f.s, u.lib.nm++;
    if (f.st === "s") u.sb += f.s, u.lib.sb += f.s;
  }
  // Everything in the exe that is not one of those functions: the strings,
  // constants, tables, library code and so on, as items of the same map.
  const KIND = D.map.kinds.map(([sec, what]) => ({ sec, what, st: what === "static libraries" ? "e" : sec === ".rdata" || sec === ".data" ? "d" : "k" }));
  let end = 0;
  const G = D.map.runs.map(([skip, size, k, ours, name, u]) => {
    const a = end + skip, file = unitName(u);
    end = a + size;
    return { a, s: size, st: KIND[k].st, kind: KIND[k], ours: !!ours, name: name || null, file, u: file ? unitBy.get(file.replace(/^src\//, "")) : undefined, data: true };
  });
  const M = F.concat(G).sort((a, b) => a.a - b.a);
  // The linker lays a file out in one run of addresses (tools/manifest.py fails
  // the build if the matched functions of two files interleave), so they say
  // where it starts and ends. The files that rule exempts (D.split) hold
  // several runs, and their strays do not cut another file's range.
  const split = new Set(D.split);
  const placed = f => f.file && f.st === "m" && !split.has(f.file);
  let prev = null;
  for (const f of F) {
    if (!f.file || f.st !== "m") continue;
    const runs = f.u.runs || (f.u.runs = []);
    if (runs.length && (f.u === prev || !split.has(f.file))) runs[runs.length - 1][1] = f.a + f.s;
    else runs.push([f.a, f.a + f.s]);
    prev = f.u;
  }
  const span = ([lo, hi]) => hex(lo) + "–" + hex(hi);
  const fileName = u => u.key.split("/").pop();
  // where a function goes, by address: its file's range, or the files either side
  function place(f) {
    const own = f.file && f.u.runs && f.u.runs.find(([lo, hi]) => f.a >= lo && f.a < hi);
    if (own) return (f.u.runs.length > 1 ? "one of " + f.u.runs.length + " ranges of its file: " : "file range ") + span(own);
    const i = d3.bisector(g => g.a).left(F, f.a);
    let j = i - 1, k = i + 1;
    while (j >= 0 && !placed(F[j])) j--;
    while (k < F.length && !placed(F[k])) k++;
    const a = F[j], b = F[k];
    if (a && b && a.u === b.u) return "inside the range of " + fileName(a.u) + ": " + span(a.u.runs.find(r => f.a < r[1]));
    return [a && fileName(a.u) + " ends " + hex(a.a + a.s), b && fileName(b.u) + " starts " + hex(b.a)].filter(Boolean).join(", ");
  }
  const last = l => l.name === "unplaced" ? 1 : 0;
  libs.sort((a, b) => last(a) - last(b) || b.bytes - a.bytes);
  for (const l of libs) l.units.sort((a, b) => a.label.localeCompare(b.label));
  const tint = d3.scaleOrdinal(["#4cb2ff", "#ffd500", "#ff7ab6", "#7be0a0", "#c77dff", "#ff9f43", "#8fa3c7"]).domain(libs.map(l => l.name));

  // --- hero ----------------------------------------------------------------------
  const C = D.counts, B = D.bytes;
  const game = C.matched + C.stub + C.named + C.unknown;
  const done = C.matched === game; // nothing left to match
  const [exeDone, exeSize] = D.exe.file, gog = D.exe.gog.file;
  const exeAt = 100 * exeDone / exeSize;
  const part = (...secs) => { const got = D.exe.areas.filter(r => secs.includes(r[0])); return [d3.sum(got, r => r[3]), d3.sum(got, r => r[2])]; };
  (function hero() {
    const pct = $("#pct");
    pct.textContent = $("#pctw").textContent = down(exeAt, 2);
    count(pct, exeAt, 1800, v => down(v, 2));
    $("#bytes").textContent = num(exeDone) + " of " + num(exeSize);
    $("#gen").innerHTML = `updated <time datetime="${esc(D.generated)}">${esc(when(made, { dateStyle: "medium", timeStyle: "short" }))}</time>` +
      (D.sha ? ' · <a href="' + GH + "/commit/" + D.sha + '">' + D.sha.slice(0, 7) + "</a>" : "");
    $("#foot").textContent = "LB1 · " + num(game) + " functions, " + num(exeSize) + " bytes of LEGOBatman.exe";

    const [libDone, libSize] = D.exe.areas.find(r => r[1] === "static libraries").slice(2).reverse();
    $("#bar").innerHTML = `<u data-w="${exeAt.toFixed(2)}"></u><u data-w="${(100 * (libSize - libDone) / exeSize).toFixed(2)}"></u>`;
    $("#builds").innerHTML = [["Steam", exeAt], ["GOG", 100 * gog[0] / gog[1]], ["The game's own code", D.pct]]
      .map(([name, p]) => `<span><b>${down(p, p === 100 ? 0 : 2)}%</b> ${name}</span>`).join("");

    const [ours, data] = part(".rdata", ".data");
    const stats = [
      ["m", C.matched, "functions matched", done ? "all of the game's code" : "of " + num(game) + ", byte for byte"],
      ["m", ours, "bytes of data from source", "of " + num(data) + ": strings, tables, globals"],
      ["", new Set(F.filter(f => f.st === "m").map(f => f.file)).size, "source files", "C and C++ in src/"],
      ["u", exeSize - exeDone, "bytes to go", "until the file's hash is the original's"],
    ];
    $("#stats").innerHTML = stats.map(s => `<div class="${s[0]}"><dt data-n="${s[1]}">${num(s[1])}</dt><dd><b>${s[2]}</b>${s[3]}</dd></div>`).join("");
    $$("#stats dt").forEach((el, i) => count(el, +el.dataset.n, 1400, v => num(Math.round(v)), 120 * i));
  })();

  // the hero's sky, city, rooftop figures and helicopters
  function scene() {
    let seed = 2008;
    const rnd = () => ((seed = Math.imul(seed ^ (seed >>> 15), seed | 1), seed ^= seed + Math.imul(seed ^ (seed >>> 7), seed | 61), ((seed ^ (seed >>> 14)) >>> 0) / 4294967296));
    const ri = (lo, hi) => Math.round(lo + rnd() * (hi - lo));

    // the night: more stars the higher you look, a few of them twinkling
    let sky = "";
    for (let i = 0; i < 420; i++) {
      const y = Math.pow(rnd(), 1.5) * 580, big = rnd() < .07;
      sky += `<circle cx="${(rnd() * 1600).toFixed(1)}" cy="${y.toFixed(1)}" r="${(big ? 1.2 + rnd() * .6 : .35 + rnd() * .65).toFixed(2)}" fill-opacity="${((.35 + rnd() * .65) * (1 - y / 660)).toFixed(2)}"/>`;
    }
    $("#sky").innerHTML = sky;
    // the stars that twinkle are elements of their own: fading one then repaints nothing else
    $("#twinkles").innerHTML = d3.range(28).map(() =>
      `<i style="left:${(rnd() * 100).toFixed(1)}%;top:${(Math.pow(rnd(), 1.5) * 62).toFixed(1)}%;animation-delay:${(rnd() * -6).toFixed(1)}s"></i>`).join("");

    // the city, three rows deep, standing on y = 360. A third of its windows are lit.
    const rect = (x, y, w, h) => `<rect x="${x}" y="${y}" width="${w}" height="${h}"/>`;
    const path = d => `<path d="${d}"/>`;
    function tower(x, w, h, kind) {
      const y = 360 - h, cx = x + w / 2;
      let s = rect(x, y, w, h);
      if (kind === "step") { // setbacks, then a mast
        let iw = w, iy = y;
        for (let i = 0; i < 3; i++) { iw = Math.round(iw * .68); const ih = ri(10, 26); iy -= ih; s += rect(cx - iw / 2, iy, iw, ih); }
        s += rect(cx - 1, iy - 30, 2, 30);
      } else if (kind === "spire") { // a steep roof between two pinnacles
        const bw = Math.min(w, 26 + ri(0, 14)), rh = Math.round(bw * (1.3 + rnd() * .8)), l = Math.round(cx - bw / 2);
        s += path(`M${l} ${y}L${cx} ${y - rh}L${l + bw} ${y}Z`) + path(`M${x} ${y}v-14l3 -8l3 8v14Z`) + path(`M${x + w} ${y}v-14l-3 -8l-3 8v14Z`) + rect(cx - 1, y - rh - 14, 2, 16);
      } else if (kind === "crown") { // arches narrowing to a needle
        let rr = w / 2, cy = y;
        for (let i = 0; i < 3; i++) { s += path(`M${cx - rr} ${cy}A${rr} ${(rr * 1.3).toFixed(1)} 0 0 1 ${cx + rr} ${cy}Z`); cy = Math.round(cy - rr * .85); rr = Math.round(rr * .62); }
        s += path(`M${cx - 2} ${cy}L${cx} ${cy - 48}L${cx + 2} ${cy}Z`);
      } else if (kind === "tank") { // a water tower on the roof
        const tx = x + ri(5, Math.max(5, w - 24));
        s += rect(x - 2, y - 3, w + 4, 3) + rect(tx, y - 22, 16, 12) + path(`M${tx - 1} ${y - 22}l9 -7l9 7Z`) + rect(tx + 1, y - 10, 2, 8) + rect(tx + 13, y - 10, 2, 8);
      } else { // a parapet, sometimes an aerial
        s += rect(x - 2, y - 3, w + 4, 3);
        if (rnd() < .45) s += rect(x + ri(5, w - 6), y - ri(14, 30), 1.5, 30);
      }
      return s;
    }
    const wins = [], roofs = [];
    function row(kinds, w0, w1, h0, h1, gap, win, tops) {
      let s = "";
      for (let x = -30; x < 1630;) {
        const w = ri(w0, w1), h = ri(h0, h1), kind = kinds[Math.floor(rnd() * kinds.length)], y = 360 - h;
        if (kind !== "lot") { // an empty lot: the row behind shows through
          s += tower(x, w, h, kind);
          if (tops) tops.push([x, x + w, y]);
          if (win) for (let wy = y + 10; wy + win[1] < 354; wy += win[1] + 6)
            for (let wx = x + 7; wx + win[0] <= x + w - 6; wx += win[0] + 5) wins.push([wx, wy, win[0], win[1], win[2]]);
        }
        x += w + (rnd() < gap ? ri(6, 26) : 0);
      }
      return s;
    }
    const far = row(["step", "spire", "crown", "flat", "step"], 34, 74, 150, 300, .5, null);
    const mid = row(["flat", "step", "spire", "tank", "crown", "flat"], 44, 96, 100, 215, .35, [3, 5, " b"]);
    const near = row(["flat", "tank", "flat", "step", "lot", "tank", "spire"], 64, 132, 46, 150, .3, [5, 7, ""], roofs);
    const order = d3.shuffler(rnd)(d3.range(wins.length)), lit = new Set(order.slice(0, Math.round(wins.length / 3)));
    // one path for a row's lit windows and one for its dark ones
    const pane = k => ["", " lit"].map((on, l) => `<path class="win${k}${on}" d="${wins.map((p, i) =>
      p[4] === k && +lit.has(i) === l ? `M${p[0]} ${p[1]}h${p[2]}v${p[3]}h${-p[2]}z` : "").join("")}"/>`).join("");
    // each figure is drawn over a copy of itself set a touch higher, which shows as the light on its upper edges
    const FIG = i => `<g class="fig" style="display:none"><line class="rope"/><g><use class="rim" href="#pose${i}" y="-1.3"/><g class="ink"><g class="pose" id="pose${i}"><path class="cape"/><path class="leg"/><path class="arm"/><path class="torso"/><circle/></g></g></g></g>`;
    // a layer for each row and one for the figures: moving them does not repaint the city
    const layer = (cls, body) => `<svg class="${cls}" viewBox="0 0 1600 360" preserveAspectRatio="xMidYMax slice">${body}</svg>`;
    $("#skyline").innerHTML =
      layer("far", '<defs><linearGradient id="mist" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-opacity="0"/><stop offset="1" stop-opacity=".6"/></linearGradient></defs>' +
        `${far}<rect x="-30" y="150" width="1660" height="210" fill="url(#mist)"/>`) +
      '<div id="patrol"></div>' + // the far helicopter's beat: behind the middle row, in front of the last
      layer("mid", `${mid}${pane(" b")}<rect x="-30" y="230" width="1660" height="130" fill="url(#mist)" opacity=".55"/>`) +
      layer("near", near + pane("")) +
      '<canvas class="spot"></canvas>' + // the searchlight's pool on the front row
      layer("actors", [0, 1, 2].map(FIG).join(""));

    let heroSeen = true, crook = () => null; // the man the police are after, while there is one about
    const cops = police(roofs, () => crook());

    // A man is chased over the front row's roofs by two caped figures, now one way, now the other, and they are
    // gone a while in between. Each plans its own way over, afresh every time: he runs, jumps and climbs; they also
    // glide or fire a line and reel in, and the smaller one likes a somersault. A plan is a list of legs in time;
    // a pose is a list of joint angles, so one move eases into the next.
    if (!calm && roofs.length > 1) {
      const rad = Math.PI / 180, n = v => v.toFixed(1), sm = v => (v = Math.max(0, Math.min(1, v)), v * v * (3 - 2 * v)), bump = u => sm(Math.min(u, 1 - u) / .2);
      const mix = (a, b, w) => a.map((v, i) => v + (b[i] - v) * w);
      const GRAV = 280; // px/s² in the city's drawing: what pulls every leap and fall down
      // a leap that ends dy lower: it rises at least `peak` over the higher end and takes at least `least` seconds.
      // `up` is how long it climbs, `d` how long it is in the air
      const arc = (dy, peak, least) => {
        const half = least ? least / 2 - dy / (GRAV * least) : 0;
        // (with `half` past `least` there is no such arc: it is a short hop upwards, and the height sets the time)
        const h = Math.max(Math.max(0, -dy) + peak, half > 0 && half < least ? GRAV * half * half / 2 : 0), up = Math.sqrt(2 * h / GRAV);
        return { up, d: up + Math.sqrt(2 * (h + dy) / GRAV) };
      };
      const pick = o => { let r = Math.random() * o.reduce((s, [w]) => s + w, 0); return (o.find(([w]) => (r -= w) < 0) || o[0])[1]; };
      const plan = (dir, f) => {
        const R = dir > 0 ? roofs : roofs.map(([a, b, y]) => [b, a, y]).reverse(), legs = [], arrive = [], hang = 25 * f.s;
        const man = f.who === 2, acrobat = f.who === 1; // neither caped nor wired, he only has his legs and arms
        let t = 0, px = R[0][0] - dir * (f.who ? 70 : 110), py = R[0][2] - (f.who ? 22 : 60);
        const leg = (k, d, x, y, o) => { legs.push({ k, t, d, x0: px, y0: py, x, y, ...o }); t += d; px = x; py = y; };
        // the smaller one turns most jumps into a somersault, forwards or back, and jumps higher for it. A runner
        // keeps his speed through the air, so from a height he carries on, up to `most`, and lands in a crouch
        const jump = (x, y, sure, most) => {
          const dy = y - py, flip = acrobat && (sure || Math.random() < .6) ? Math.random() < .3 ? -1 : 1 : 0, peak = flip ? 14 : 6;
          const carried = px + dir * f.v * .85 * arc(dy, peak, 0).d;
          if (most != null && dir * (carried - x) > 0 && dir * (most - x) > 0) x = dir * (carried - most) > 0 ? most : carried;
          const { up, d } = arc(dy, peak, Math.max(flip ? .62 : 0, Math.abs(x - px) / (1.25 * f.v)));
          leg("jump", d, x, y, { up, flip });
          if (dy > 18) land(dy, most);
        };
        const land = (dy, most) => { // the knees take it, and he is still going
          const d = .14 + Math.min(.18, dy / 500), room = most == null ? 1e3 : dir * (most - px) + 18;
          leg("land", d, px + dir * Math.max(0, Math.min(f.v * .55 * d, room)), py);
        };
        const line = (ax, ay, x, y, sag) => { leg("aim", .28, px, py, { ax, ay }); leg("reel", .2 + Math.hypot(x - px, y - py) / 260, x, y, { ax, ay, sag }); };
        R.forEach(([a, b, y], i) => {
          const dy = y - py, ex = a + dir * (5 + Math.max(0, Math.min(18, dy * .3))), gap = Math.abs(ex - px), o = []; // a drop carries further out
          const most = b - dir * 22;
          if (!i) f.who ? jump(ex, y) : leg("glide", 1.1, ex, y);
          else {
            if (gap <= 90 && dy >= -24 && dy <= (f.who ? 110 : 75)) o.push([f.who ? 5 : 3, "jump"]);
            if (gap <= 55 && dy < -24 && dy >= -95) o.push([3, "climb"]);
            if (!f.who && (dy >= 26 || gap > 80 && dy >= -5)) o.push([4, "glide"]);
            // a line only goes across and up: nobody is winched down
            if (!man && dy < 26 && (!o.length || gap > 40 || dy < -24)) o.push([2, "line"]);
            if (!o.length) o.push([1, dy < -24 ? "climb" : "jump"]);
            const m = pick(o);
            if (m === "jump") jump(ex, y, false, most);
            else if (m === "glide") { leg("glide", .35 + gap / 170 + Math.abs(dy) / 240, ex, y); if (dy > 18) land(dy / 3, most); }
            else if (m === "climb") { // leap at the wall, scramble up it, pull up over the edge
              const wx = a - dir * 3, top = y + hang, grab = Math.max(top, py - 12), { up, d } = arc(grab - py, 2, Math.abs(wx - px) / (1.25 * f.v));
              leg("leap", d, wx, grab, { up });
              if (grab > top + 1) leg("scale", (grab - top) / 55, wx, top);
              leg("mantle", .5, ex, y);
            } else line(a, y, ex, y, dy > -12 ? Math.min(16, gap * .14) : 0);
          }
          const end = b - dir * 4, far = Math.abs(end - px);
          if (acrobat && far > 90 && Math.random() < .35) { // and sometimes one in the middle of a roof, for the fun of it
            const go = px + dir * far * (.2 + Math.random() * .4);
            leg("run", Math.abs(go - px) / f.v, go, y); jump(go + dir * 30, y, 1);
          }
          leg("run", Math.abs(end - px) / f.v, end, y);
          arrive.push(t);
        });
        // and away, off the edge of the picture
        if (man) jump(px + dir * 150, py + 40); else line(px + dir * 150, py - 90, px + dir * 150, py - 90, 0);
        return { legs, arrive, T: t };
      };
      const at = (L, u) => {
        const k = L.k, e = sm(u), dx = L.x - L.x0, dy = L.y - L.y0, sec = u * L.d;
        return k === "jump" || k === "leap" ? [L.x0 + dx * u, L.y0 + GRAV * sec * (sec / 2 - L.up)]
          : k === "glide" ? [L.x0 + dx * u, L.y0 + dy * e - 9 * Math.sin(Math.PI * Math.min(1, u / .4))] // off the edge with a hop
          : k === "reel" ? [L.x0 + dx * e, L.y0 + dy * e + L.sag * Math.sin(Math.PI * e)]
          : k === "mantle" ? [L.x0 + dx * sm((u - .35) / .65), L.y0 + dy * sm(u / .75)]
          : [L.x0 + dx * u, L.y0 + dy * u];
      };
      // A pose, in degrees: lean; thigh and knee of each leg; shoulder and elbow of each arm; a turn of the whole
      // body; how far it is off the ground (0 to 1); how far the cape is spread (0 to 1).
      const TUCK = [35, 100, 125, 92, 125, 55, 110, 45, 110, 0, 1, 0];
      const pose = (L, u, f, x, y, dir, t) => {
        const k = L.k, w = bump(u);
        if (k === "run") {
          const p = dir * x * 6.283 / (34 * f.s), s = Math.sin(p), c = Math.cos(p - .5);
          return [13, 8 + 40 * s, 14 + 85 * Math.max(0, c), 8 - 40 * s, 14 + 85 * Math.max(0, -c), -5 - 40 * s, 80, 40 * s - 5, 80, 0, 0, 0];
        }
        if (k === "jump") { // knees up and an arm thrown forward going up; legs reaching and arms out coming down
          const j = mix([16, 70, 80, -25, 45, 115, 25, -55, 45, 0, w, 0], [5, 34, 38, 2, 20, 140, 20, 110, 35, 0, w, 0], sm((u * L.d - L.up) / .24 + .5));
          if (!L.flip) return j;
          const q = mix(j, TUCK, sm(Math.min(u, 1 - u) / .18));
          q[9] = L.flip * 360 * sm((u - .1) / .8) % 360; q[10] = w;
          return q;
        }
        if (k === "land") return mix([8, 34, 38, 2, 22, 40, 40, 10, 40, 0, 0, 0], [34, 82, 125, 30, 120, 30, 55, -25, 45, 0, 0, 0], Math.sin(Math.PI * Math.pow(u, .7)));
        if (k === "glide") return [0, -6, 8, 6, 18, 160, 0, 140, 10, 68 * w, w, w];
        if (k === "leap") return [18 - 12 * u, 55 - 10 * u, 60 + 30 * u, 60 * u - 30, 30 + 60 * u, 70 + 95 * u, 30 - 25 * u, 190 * u - 40, 30, 0, sm(u / .2), 0];
        if (k === "scale") { const s = Math.sin(y * .55); return [6, 55 + 25 * s, 100 + 25 * s, 55 - 25 * s, 100 - 25 * s, 165 + 12 * s, 12 - 10 * s, 165 - 12 * s, 12 + 10 * s, 0, 1, 0]; }
        if (k === "mantle") { const m = Math.sin(Math.PI * u); return [6 + 30 * m, 55 - 45 * u + 45 * m, 100 - 90 * u + 30 * m, 55 - 63 * u, 100 - 92 * u, 165 - 150 * u, 12 + 60 * m, 165 - 165 * u, 12 + 60 * m, 0, 1 - sm(u), 0]; }
        // aim and reel: one arm along the line, the body turned towards it
        const reel = k === "reel", up = Math.max(-30, Math.min(120, Math.atan2(dir * (L.ax - x), y - 17 * f.s - L.ay) / rad));
        const turn = reel ? Math.max(-10, Math.min(55, up * .5)) * w : 0, sw = reel ? 8 * Math.sin(t * 6) : 0;
        return [reel ? 0 : 2, 14 + sw, reel ? 30 : 10, -14 - sw, reel ? 22 : 4, 180 - up + turn, 0, -15, 25, turn, reel ? w : 0, 0];
      };
      // two bones of length m from (ox, oy): the first at angle a from straight down, the second bent by c; the foot adds a toe
      const limb = (ox, oy, a, c, m, toe) => {
        const jx = ox + m * Math.sin(a * rad), jy = oy + m * Math.cos(a * rad), q = (a + c) * rad, ex = jx + m * Math.sin(q), ey = jy + m * Math.cos(q);
        return [jx, jy, ex, ey, ex + toe * Math.cos(q), ey - toe * Math.sin(q)];
      };
      const draw = (f, t, dir, dt) => {
        const P = f.plan, on = t >= 0 && t < P.T;
        f.g.style.display = on ? "" : "none";
        if (!on) { f.px = null; return; }
        while (f.i < P.legs.length - 1 && P.legs[f.i + 1].t <= t) f.i++;
        const L = P.legs[f.i], u = Math.min(1, (t - L.t) / L.d), [x, y] = at(L, u), s = f.s, K = P.legs[f.i - 1];
        let p = pose(L, u, f, x, y, dir, t);
        if (K && t - L.t < .14) p = mix(pose(K, 1, f, K.x, K.y, dir, t), p, sm((t - L.t) / .14));
        const [lean, t1, k1, t2, k2, s1, e1, s2, e2, rot, air, wide] = p;
        // the hip is the origin; the lower foot stands on the roof unless the figure is in the air
        const l1 = limb(0, 0, t1, -k1, 5.5, 2), l2 = limb(0, 0, t2, -k2, 5.5, 2), low = Math.max(l1[3], l1[5], l2[3], l2[5]), hip = -(low + (10.5 - low) * air);
        const nx = 8.5 * Math.sin(lean * rad), ny = -8.5 * Math.cos(lean * rad), a1 = limb(nx * .9, ny * .9, s1, e1, 4.1, 0), a2 = limb(nx * .9, ny * .9, s2, e2, 4.1, 0);
        f.leg.setAttribute("d", "M0 0L" + l1.map(n).join(" ") + "M0 0L" + l2.map(n).join(" "));
        f.arm.setAttribute("d", `M${n(nx * .9)} ${n(ny * .9)}L${a1.slice(0, 4).map(n).join(" ")}M${n(nx * .9)} ${n(ny * .9)}L${a2.slice(0, 4).map(n).join(" ")}`);
        f.torso.setAttribute("d", `M0 0L${n(nx)} ${n(ny)}`);
        f.head.setAttribute("cx", n(nx + 2.9 * Math.sin(lean * .5 * rad))); f.head.setAttribute("cy", n(ny - 2.9 * Math.cos(lean * .5 * rad)));
        f.body.setAttribute("transform", `translate(${n(x)} ${n(y)}) scale(${dir * s} ${s}) translate(0 ${n(hip)}) rotate(${n(rot)} 0 -4)`);
        // the cape trails behind the way the figure is moving, a little late, and flutters with speed
        const vx = f.px == null || !dt ? 0 : (x - f.px) / dt, vy = f.px == null || !dt ? 0 : (y - f.py) / dt, late = 1 - Math.exp(-dt * 8);
        f.px = x; f.py = y; f.cx += (-vx / 110 - f.cx) * late; f.cy += (.55 - vy / 110 - f.cy) * late;
        if (f.who === 2) return; // no cape, no line
        const fl = (Math.sin(t * 11 + f.who * 2) * (3 + Math.min(6, Math.hypot(vx, vy) / 16)) - rot) * rad, cl = Math.hypot(f.cx, f.cy) || 1;
        const wx = dir * f.cx / cl, wy = f.cy / cl, cx = wx * Math.cos(fl) - wy * Math.sin(fl), cy = wx * Math.sin(fl) + wy * Math.cos(fl);
        const len = f.who ? 9.5 : 14 - 2 * wide, wid = f.who ? 2.8 : 3.4 + 8 * wide, pt = (a, b) => `${n(nx + cx * a - cy * b)} ${n(ny + cy * a + cx * b)}`;
        f.cape.setAttribute("d", f.who
          ? `M${pt(0, 1.3)}Q${pt(len * .5, wid)} ${pt(len, wid)}Q${pt(len + 1.6, 0)} ${pt(len, -wid)}Q${pt(len * .5, -wid)} ${pt(0, -1.3)}Z`
          : `M${pt(0, 1.4)}Q${pt(len * .5, wid * .95)} ${pt(len, wid)}L${pt(len * .78, wid * .45)} ${pt(len * 1.06, 0)} ${pt(len * .78, -wid * .45)} ${pt(len, -wid)}Q${pt(len * .5, -wid * .95)} ${pt(0, -1.4)}Z`);
        const line = L.k === "aim" || L.k === "reel" && u < .92;
        f.rope.style.display = line ? "" : "none";
        if (line) { // from the hand, which the body's turn has moved, to the anchor
          const r = rot * rad, qy = a1[3] + 4, hx = x + dir * s * (a1[2] * Math.cos(r) - qy * Math.sin(r)), hy = y + s * (a1[2] * Math.sin(r) + qy * Math.cos(r) - 4 + hip), far = L.k === "aim" ? u : 1;
          [["x1", hx], ["y1", hy], ["x2", hx + (L.ax - hx) * far], ["y2", hy + (L.ay - hy) * far]].forEach(([k, v]) => f.rope.setAttribute(k, n(v)));
        }
      };
      const cast = $$("#skyline .fig").map((g, who) => { // Batman, Robin, the man they are after
        const [rope, body] = g.children, [rim, ink] = body.children, [cape, leg, arm, torso, head] = ink.firstElementChild.children;
        head.setAttribute("r", [2.4, 2.6, 2.5][who]);
        if (who === 2) rope.style.display = "none";
        return { g, rope, body, rim, ink, cape, leg, arm, torso, head, who, s: [1, .8, .92][who], v: [100, 96, 104][who], lag: 0 };
      });
      const man = cast[2], lead = 2.5; // the helicopter is after him this many seconds before he shows
      let t0 = 0, last = 0, seen = true, dir = 1, run = 0, ins = 0, end = 0;
      const where = (f, t) => {
        const legs = f.plan.legs;
        let i = 0;
        while (i < legs.length - 1 && legs[i + 1].t <= t) i++;
        return at(legs[i], Math.max(0, Math.min(1, (t - legs[i].t) / legs[i].d)));
      };
      // when a figure is between the picture's two edges: first and last second of the pass
      const showing = (f, [lo, hi]) => {
        let a = null, b = 0;
        for (let t = f.lag; t < f.plan.T / f.rate + f.lag; t += .1) {
          const [x] = where(f, (t - f.lag) * f.rate);
          if (x > lo - 10 && x < hi + 10) { a ??= t; b = t; }
        }
        return [a ?? 0, b];
      };
      // all three plan the crossing, the capes setting off late enough never to close on him;
      // `wait` seconds from now he comes into the picture
      const start = (now, wait, view) => {
        dir = Math.random() < .5 ? -1 : 1; run++;
        cast.forEach(f => { f.plan = plan(dir, f); f.i = 0; f.px = null; f.cx = 0; f.cy = .55; f.rate = 1; });
        [[cast[0], 2.4], [cast[1], 3.7]].forEach(([f, behind]) => {
          f.rate = Math.max(.9, Math.min(1.15, f.plan.T / man.plan.T));
          f.lag = Math.max(behind, ...man.plan.arrive.map((t, i) => t + behind - f.plan.arrive[i] / f.rate));
        });
        const spans = cast.map(f => showing(f, view));
        ins = spans[man.who][0];
        end = Math.max(...spans.map(s => s[1]));
        t0 = now + (wait - ins) * 1000;
      };
      crook = () => {
        const t = (last - t0) / 1000;
        if (!run || t < ins - lead || t > man.plan.T) return null;
        const [x, y] = where(man, t);
        return { run, dir, v: man.v, p: [x, y - 14] };
      };
      // caught in the near helicopter's light, a figure is lit as the roofs are: a wash, its upper edges bright
      const tone = k => `color-mix(in srgb, rgb(var(--beam)) ${Math.round(100 * k)}%, var(--near))`;
      const lit = f => {
        const k = f.px == null ? 0 : cops.lit(f.px, f.py - 12);
        f.ink.style.color = k > .03 ? tone(.24 * k) : "";
        f.rim.style.color = tone(.6 * k);
        f.rim.style.display = k > .03 ? "" : "none";
      };
      new IntersectionObserver(es => { seen = es[0].isIntersecting; }).observe($("#skyline"));
      const tick = now => {
        requestAnimationFrame(tick);
        const dt = Math.min(.05, (now - last) / 1000), view = cops.view();
        last = now;
        if (!view) return; // the city has not been measured yet
        if (!run) start(now, 1, view); // the chase is on as the page opens
        if (heroSeen) cops.step(dt);
        if (!seen) return;
        const t = (now - t0) / 1000;
        cast.forEach(f => { draw(f, (t - f.lag) * f.rate, dir, dt); lit(f); });
        if (t > end) start(now, 8 + Math.random() * 14, view);
      };
      requestAnimationFrame(tick);
    }
    const hero = $(".hero");
    // nothing in the hero animates while it is scrolled off the screen
    new IntersectionObserver(es => { heroSeen = es[0].isIntersecting; hero.classList.toggle("away", !heroSeen); }).observe(hero);
    if (!calm) { // parallax: the further back, the slower it leaves
      const back = [[$("#skyline .far"), 70], [$("#skyline .mid"), 30], [$("#sky"), 120]];
      let queued = false;
      const drift = () => {
        queued = false;
        const p = Math.max(0, Math.min(1, (scrollY - hero.offsetTop) / hero.offsetHeight));
        back.forEach(([el, by]) => el.style.transform = `translateY(${p * by}px)`);
      };
      addEventListener("scroll", () => { if (!queued) queued = true, requestAnimationFrame(drift); }, { passive: true });
    }
  }

  // Two police helicopters over Gotham, all black. One walks a slow beat behind the city. The other is after the
  // man on the roofs: it comes on with him, holds its light on him and follows him off the picture. Both fly by
  // tilting, so they lean to set off, flare to stop and rock as they settle, and their lamps
  // are heavy things that swing round late. `crook` says where the man is in the city's drawing and which way he
  // is going. Returns `step`, to move them on by dt seconds; `view`, the drawing's left and right edges on screen;
  // and `lit`, how strongly the near light falls on a point of the drawing.
  function police(roofs, crook) {
    const HELI = '<svg viewBox="0 0 92 40"><ellipse class="blur" cx="60" cy="6.5" rx="47" ry="2.2"/><circle class="disc" cx="9" cy="15" r="8"/><path d="M5 9h8l3 9 28 1v6L11 20H8Z"/><path d="M40 21Q42 12 60 12Q84 13 88 24Q86 32 72 32H52Q40 31 40 21Z"/>' +
      '<path class="rail" d="M54 31l-3 6M72 31l3 6M46 37h34q5 0 6-4M62 12V7"/></svg>';
    const scene = $(".scene"), beam = css("--beam");
    for (const id of ["#air", "#patrol"])
      $(id).innerHTML = `<i class="search"></i><div class="heli"><div class="craft">${HELI}<i class="rotor"></i><i class="tail"></i><i class="lamp"></i></div></div>`;
    const rand = (a, b) => a + Math.random() * (b - a), clamp = (v, a, b) => Math.max(a, Math.min(b, v));
    // the hero in px (W x H), the skyline at its foot (SH) and where its 1600 x 360 drawing lands (s, ox, oy)
    let W = 0, H = 0, SH = 0, s = 1, ox = 0, oy = 0, small = 1, now = 0, frame = 0;
    const sx = vx => ox + vx * s, sy = vy => H - SH + oy + vy * s;
    const roofAt = x => { const vx = (x - ox) / s, r = roofs.find(([a, b]) => vx >= a && vx <= b); return sy(r ? r[2] : 345); };
    // the two keep to their own heights: the far one high up, the near one down over the roofs
    const top = () => H * .42, low = () => Math.max(top() + 40, H - SH * .72);

    // the front row lit up: its shapes in the searchlight's colour, the roof edges brightest
    const lightmap = document.createElement("canvas"), pool = $("#skyline .spot");
    function paint() {
      const solid = document.createElement("canvas"), rim = document.createElement("canvas");
      for (const c of [solid, rim, lightmap]) { c.width = W; c.height = SH; }
      const g = solid.getContext("2d");
      g.setTransform(s, 0, 0, s, ox, oy);
      g.fillStyle = `rgb(${beam})`;
      for (const e of $$("#skyline .near > rect, #skyline .near > path:not([class])"))
        if (e.tagName === "rect") g.fillRect(...["x", "y", "width", "height"].map(a => +e.getAttribute(a)));
        else g.fill(new Path2D(e.getAttribute("d")));
      const r = rim.getContext("2d");
      r.drawImage(solid, 0, 0);
      r.globalCompositeOperation = "destination-out";
      r.drawImage(solid, 0, 2);
      const m = lightmap.getContext("2d");
      m.globalAlpha = .19; m.drawImage(solid, 0, 0);
      m.globalAlpha = .55; m.drawImage(rim, 0, 0);
    }

    const copter = (id, o) => ({
      el: $(".heli", $(id)), craft: $(".craft", $(id)), beam: $(".search", $(id)),
      x: 0, y: 0, vx: 0, vy: 0, tilt: 0, spin: 0, yaw: 0, yawing: 0, goal: 0, turned: -9, tx: 0, ty: 0, next: 0,
      ax: 0, ay: 0, avx: 0, avy: 0, len: 1, ...o,
    });
    const cop = copter("#air", { size: 1.15, vmax: 160, amax: 55, run: 0, dir: -1 });
    const beat = copter("#patrol", { size: .55, vmax: 40, amax: 12, look: 0, lx: 0, ly: 0 });

    // it flies as a helicopter does: the rotor tilts, late and a little past the mark, and the tilt is what moves
    // it. `heading` holds it facing one way, `pace` is how fast what it is after is moving.
    function fly(c, dt, heading = 0, pace = 0) {
      const G = 230, air = .3, vmax = c.vmax * small, amax = c.amax * small;
      // never quite holding station
      const tx = c.tx + (Math.sin(now * .31 + c.size * 9) * 16 + Math.sin(now * .83) * 6) * small, ty = c.ty + Math.sin(now * .53 + c.size * 5) * 9;
      // it comes round only for a long leg, not often, and takes its time about it
      const way = heading || (now - c.turned > 7 && Math.abs(c.tx - c.x) > 180 * small ? Math.sign(c.tx - c.x) : 0);
      if (way && c.goal !== (way > 0 ? 0 : Math.PI)) { c.goal = way > 0 ? 0 : Math.PI; c.turned = now; }
      c.yawing += (2.9 * (c.goal - c.yaw) - 3.4 * c.yawing) * dt;
      c.yaw += c.yawing * dt;
      // nose first: it may drift back a touch, never fly off backwards
      let want = clamp((tx - c.x) * .45 + pace, -vmax, vmax);
      want = c.goal ? Math.min(want, 12) : Math.max(want, -12);
      const push = clamp((want - c.vx) * .9, -amax, amax);
      c.spin += (5.8 * (clamp((push + air * c.vx) / G, -.3, .3) - c.tilt) - 1.7 * c.spin) * dt;
      c.tilt += c.spin * dt;
      c.vx += (G * c.tilt - air * c.vx) * dt;
      c.vy += (clamp((ty - c.y) * .5, -26, 26) - c.vy * 1.05) * dt;
      c.x += c.vx * dt; c.y += c.vy * dt;
    }

    // swings the lamp towards (x, y): it has weight, so it is slow to get going and runs a little past
    function swing(c, dt, x, y, w, most, pace = 0) {
      c.avx += clamp(w * w * (x - c.ax) + 1.7 * w * (pace - c.avx), -most, most) * dt;
      c.avy += clamp(w * w * (y - c.ay) - 1.7 * w * c.avy, -most, most) * dt;
      c.ax += c.avx * dt; c.ay += c.avy * dt;
    }

    function hunt(dt) {
      const c = cop, f = crook();
      if (!f) { // he is out of the picture: after him, light and all
        c.tx = c.dir > 0 ? W + 420 : -420;
        fly(c, dt, c.dir);
        swing(c, dt, c.dir > 0 ? W + 300 : -300, c.ay, 1.1, 180);
        return;
      }
      const px = sx(f.p[0]), py = sy(f.p[1]), pace = f.dir * f.v * s;
      c.tx = px - f.dir * 150 * small; c.ty = clamp(py - 230 * small, top(), low());
      if (f.run !== c.run) { // a new one to chase: come on after him from the side he does
        c.run = f.run; c.dir = f.dir;
        if (c.x < -60 || c.x > W + 60) {
          const yaw = f.dir > 0 ? 0 : Math.PI;
          Object.assign(c, { x: c.tx - f.dir * 80, y: c.ty, vx: pace, vy: 0, tilt: 0, spin: 0, yaw, goal: yaw, yawing: 0, ax: px, ay: py, avx: pace, avy: 0 });
        }
      }
      fly(c, dt, f.dir, pace);
      swing(c, dt, px, py, 2.4, 300, pace);
    }

    function patrol(dt) {
      const c = beat;
      if ((c.next -= dt) <= 0) { // always to the other half of the sky from the other one
        const right = cop.x < W / 2, off = Math.random() < .2;
        const tx = off ? right ? W + 120 : -120 : (right ? rand(.58, .94) : rand(.06, .42)) * W;
        Object.assign(c, { tx, ty: rand(H * .32, H * .42), next: !off && Math.random() < .3 ? rand(45, 70) : rand(18, 32) });
      }
      fly(c, dt);
      if ((c.look -= dt) <= 0) Object.assign(c, { look: rand(2.5, 6), lx: rand(-200, 200) * small, ly: H - SH * rand(.35, .6) });
      swing(c, dt, c.x + c.lx, c.ly, 1, 90);
    }

    // full strength close to, about a third of it from high up
    const strength = len => clamp(1.45 - len / 380, .35, 1);
    function draw(c) {
      const far = c === beat, base = far ? H - SH : 0; // the far one is placed within the skyline
      // coming round, it swings out towards us: a circle seen from the side
      const turn = Math.sin(c.yaw), size = c.size * small * (1 + .14 * turn), x = c.x, y = c.y + 14 * turn * small;
      const cs = Math.cos(c.yaw), face = (cs < 0 ? -1 : 1) * Math.max(.38, Math.abs(cs));
      c.el.style.transform = `translate(${x}px,${y - base}px) scale(${size})`;
      c.craft.style.transform = `rotate(${c.tilt}rad) scaleX(${face})`;
      // the lamp hangs under the nose, at (28, 13) from the middle
      const cos = Math.cos(c.tilt), sin = Math.sin(c.tilt), lx = x + size * (28 * face * cos - 13 * sin), ly = y + size * (28 * face * sin + 13 * cos);
      const dx = c.ax - lx, dy = c.ay - ly, len = c.len = Math.hypot(dx, dy);
      // it runs a little past where it is aimed and dies away there, fainter the further it has to reach
      c.beam.style.transform = `translate(${lx}px,${ly - base}px) rotate(${-Math.atan2(dx, dy)}rad) scale(${clamp(len / 320, .4, 1) * small * (far ? .6 : 1)},${len * 1.18 / 400})`;
      c.beam.style.opacity = strength(len) * (far ? .55 : 1);
    }

    // the near light's pool on the front row: wider and weaker the further off the helicopter is
    const spread = () => pool.width / 2 * clamp(.45 + cop.len / 600, .55, 1);
    function shine() {
      const g = pool.getContext("2d"), cw = pool.width, ch = pool.height;
      // whole pixels only: off the grid, the lit edges crawl against the buildings'
      const left = Math.round(cop.ax - cw / 2), up = Math.round(cop.ay - (H - SH) - ch / 2);
      pool.style.transform = `translate(${left}px,${up}px)`;
      pool.style.opacity = strength(cop.len);
      if (left > W || left < -cw) return; // away with the helicopter
      const round = (radius, stops) => { // a flattened round of light in the middle of the canvas
        const p = g.createRadialGradient(cw / 2, cw / 2, 0, cw / 2, cw / 2, radius);
        stops.forEach(([at, a]) => p.addColorStop(at, `rgba(${beam},${a})`));
        g.fillStyle = p;
        g.setTransform(1, 0, 0, ch / cw, 0, 0); g.fillRect(0, 0, cw, cw); g.setTransform(1, 0, 0, 1, 0, 0);
      };
      g.globalCompositeOperation = "source-over";
      g.clearRect(0, 0, cw, ch);
      g.drawImage(lightmap, left, up, cw, ch, 0, 0, cw, ch);
      g.globalCompositeOperation = "destination-in";
      round(spread(), [[0, 1], [.45, .75], [1, 0]]);
      g.globalCompositeOperation = "destination-over"; // and the haze it makes in the air there
      round(spread(), [[0, .09], [.5, .05], [1, 0]]);
    }
    // the same round of light, for what is not painted into it
    function lit(vx, vy) {
      const r = spread(), e = Math.hypot((sx(vx) - cop.ax) / r, (sy(vy) - cop.ay) / (r * pool.height / pool.width));
      return strength(cop.len) * clamp(e < .45 ? 1 - .55 * e : .75 * (1 - e) / .55, 0, 1);
    }

    function step(dt) {
      if (!W) return;
      now += dt;
      hunt(dt); patrol(dt);
      draw(cop); draw(beat);
      // the pool is the one thing repainted: soft light, so one pixel per px will do
      shine();
    }

    new ResizeObserver(() => {
      const first = !W, was = W;
      W = scene.clientWidth; H = scene.clientHeight; SH = $("#skyline").clientHeight;
      s = Math.max(W / 1600, SH / 360); ox = (W - 1600 * s) / 2; oy = SH - 360 * s;
      small = W <= 640 ? .7 : 1;
      paint();
      pool.width = 260 * small; pool.height = 170 * small;
      if (first) {
        // the near one waits off the picture for a chase; held still, it hangs in it
        const x = calm ? W * .7 : -500;
        Object.assign(cop, { x, y: H * .5, tx: x, ty: H * .5, yaw: Math.PI, goal: Math.PI, ax: calm ? W * .62 : -300 });
        cop.ay = roofAt(cop.ax);
        Object.assign(beat, { x: W * .18, y: H * .36, tx: W * .8, ty: H * .38, next: 25, ax: W * .24, ay: H - SH * .5 });
      } else for (const c of [cop, beat]) Object.assign(c, { x: c.x * W / was, tx: c.tx * W / was, ax: c.ax * W / was });
      draw(cop); draw(beat); shine();
    }).observe(scene);
    return { step, lit, view: () => W ? [-ox / s, (W - ox) / s] : null };
  }

  // the hero's numbers get a frame on screen before the maps and panels are built
  await new Promise(r => requestAnimationFrame(() => setTimeout(r)));

  // --- the map ---------------------------------------------------------------------
  const cv = $("#cv"), ctx = cv.getContext("2d"), stage = $("#stage"), tip = $("#tip");
  // the exe map is the file, first byte to last: its sections' bytes laid end to end
  const REG = D.map.sections.map(([, a, size]) => [a, a + size]), BASE = [], KMAX = 500;
  let SPAN = 0;
  for (const [lo, hi] of REG) { BASE.push(SPAN); SPAN += hi - lo; }
  const offOf = a => { let i = REG.length - 1; while (i && a < REG[i][0]) i--; return BASE[i] + a - REG[i][0]; };
  const addrOf = o => { let i = REG.length - 1; while (i && o < BASE[i]) i--; return REG[i][0] + o - BASE[i]; };
  const RAMP = d3.range(101).map(i => d3.interpolateRdYlGn(i / 100));
  const S = { view: "addr", mode: "match", labels: true, blk: null, area: null, hits: null, hover: null, pin: null };
  const T = { addr: d3.zoomIdentity, tree: d3.zoomIdentity };
  let W = 0, H = 0, GUT = 78, rows = 0, BPR = 0, RH = 0, bands = [], leaves = [], groups = [], mapped = false, hatch = null, pal = {};
  const ink = new Map();
  const inkOn = c => { let v = ink.get(c); if (!v) ink.set(c, v = d3.lab(c).l > 62 ? "#101010" : "#ffffff"); return v; };
  let all = true; // no file is switched off: what is in none shows too
  const lit = f => f.data ? (f.u ? f.u.on : all) && !S.blk && S.area == null && (!S.hits || S.hits.has(f)) : f.st !== "l" && f.u.on && (!S.blk || f.blk === S.blk) && (S.area == null || f.area === S.area) && (!S.hits || S.hits.has(f));

  function palette() {
    pal = { m: css("--good"), s: css("--stub"), n: css("--named"), u: css("--todo"), l: css("--lib"), ours: css("--ours"), d: css("--left"), e: css("--vendor"), k: css("--linker"), accent: css("--accent"), bg: css("--map-bg"), dim: css("--dim") };
    const p = document.createElement("canvas"); p.width = p.height = 8;
    const g = p.getContext("2d");
    g.fillStyle = "#b8860b"; g.fillRect(0, 0, 8, 8); g.strokeStyle = "#5c4300"; g.lineWidth = 2;
    g.beginPath(); g.moveTo(-2, 6); g.lineTo(6, -2); g.moveTo(2, 10); g.lineTo(10, 2); g.stroke();
    hatch = ctx.createPattern(p, "repeat");
  }
  function fill(f) {
    if (f.data) return f.ours ? pal.ours : pal[f.st];
    if (S.mode === "status") return pal[f.st];
    if (f.st === "l") return pal.l;
    if (f.st === "m") return RAMP[100];
    if (f.st === "s") return f.fz == null ? hatch : RAMP[Math.round(f.fz)];
    return RAMP[0];
  }
  const textOn = f => { const c = fill(f); return typeof c === "string" ? inkOn(c) : "#101010"; };

  function layout() {
    const r = stage.getBoundingClientRect(), dpr = window.devicePixelRatio || 1;
    W = Math.round(r.width); H = Math.round(r.height);
    GUT = W < 560 ? 68 : 78; // the exe map's gutter: section and library names
    cv.width = W * dpr; cv.height = H * dpr;
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    // exe map: rows of BPR bytes, the whole file on screen at 1x
    rows = Math.max(40, Math.floor(H / 5.2));
    BPR = Math.ceil(SPAN / rows / 256) * 256;
    rows = Math.ceil(SPAN / BPR); RH = H / rows;
    const tally = d3.range(rows).map(() => new Map());
    for (const f of M) { // what most of a row is: a library of the game's code, or a section
      const name = f.data ? f.st === "e" ? "libraries" : f.kind.sec : f.u ? f.u.lib.name : "libraries";
      let off = offOf(f.a), left = f.s;
      while (left > 0) {
        const r = Math.floor(off / BPR), n = Math.min(left, (r + 1) * BPR - off), m = tally[r];
        m.set(name, (m.get(name) || 0) + n); off += n; left -= n;
      }
    }
    bands = [];
    tally.forEach((m, i) => {
      const top = d3.greatest(m, d => d[1]), name = top ? top[0] : null, b = bands[bands.length - 1];
      if (b && (b.name === name || !name)) b.r1 = i; else if (name) bands.push({ name, r0: i, r1: i });
    });
    mapped = false;
    if (S.view === "tree") treemap();
  }

  // function sizes: library > file > function, area = bytes. Built when that view is first shown.
  function treemap() {
    if (mapped) return;
    mapped = true;
    const root = d3.hierarchy({ kids: libs.map(l => ({ lib: l, kids: l.units.map(u => ({ unit: u, kids: u.fns })) })) }, d => d.kids)
      .sum(d => d.kids ? 0 : d.s).sort((a, b) => b.value - a.value);
    d3.treemap().size([W, H]).tile(d3.treemapSquarify.ratio(1.25)).round(false)
      .paddingOuter(d => d.depth === 0 ? 3 : d.depth === 1 ? 2.5 : 0)
      .paddingTop(d => d.depth === 1 ? 17 : 0).paddingInner(d => d.depth === 0 ? 5 : d.depth === 1 ? 1.6 : 0)(root);
    leaves = root.leaves().map(n => ({ f: n.data, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const n of leaves) n.f.box = n;
    groups = root.descendants().filter(n => n.depth === 1 || n.depth === 2).map(n => ({ lib: n.data.lib, unit: n.data.unit, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const g of groups) (g.unit || g.lib).box = g;
  }

  // one zoom for both views; each keeps its own transform
  const zoom = d3.zoom().scaleExtent([1, KMAX])
    .constrain(t => {
      const left = S.view === "addr" ? GUT : 0, k = t.k;
      return d3.zoomIdentity.translate(Math.min(left * (1 - k), Math.max(W * (1 - k), t.x)), Math.min(0, Math.max(H * (1 - k), t.y))).scale(k);
    })
    // touch: one finger scrolls the page past an unzoomed map; two fingers, or any once zoomed in, are the map's
    .filter(e => (!e.ctrlKey || e.type === "wheel") && !e.button &&
      (e.type !== "wheel" || ((e.deltaY < 0 || T[S.view].k > 1) && performance.now() - scrolled > 350)) &&
      (!e.touches || e.touches.length > 1 || T[S.view].k > 1))
    .on("start", () => stage.classList.add("grab")).on("end", () => stage.classList.remove("grab"))
    .on("zoom", e => { T[S.view] = e.transform; stage.classList.toggle("zoomed", e.transform.k > 1); draw(); });
  let scrolled = 0;
  addEventListener("scroll", () => { scrolled = performance.now(); tip.style.display = "none"; }, { passive: true });
  const sel = d3.select(cv).call(zoom);

  let queued = false;
  function draw() {
    if (queued) return;
    queued = true;
    requestAnimationFrame(() => { queued = false; paint(); });
  }
  function paint() {
    const t = T[S.view];
    ctx.globalAlpha = 1; ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, W, H);
    if (S.view === "addr") paintAddr(t); else paintTree(t);
    hint(t);
  }
  const clip = (s, w, cw) => { const n = Math.floor(w / cw); return n >= s.length ? s : n < 4 ? "" : s.slice(0, n - 1) + "…"; };

  // the screen rectangles of one function on the address map (it may wrap rows)
  function spans(f, t, fn) {
    const k = t.k, rh = RH * k, ppb = (W - GUT) / BPR * k, x0 = GUT * k + t.x;
    let off = offOf(f.a), left = f.s;
    while (left > 0) {
      const r = Math.floor(off / BPR), c = off - r * BPR, n = Math.min(left, BPR - c);
      fn(x0 + c * ppb, t.y + r * rh, n * ppb, rh);
      off += n; left -= n;
    }
  }
  function paintAddr(t) {
    const k = t.k, rh = RH * k, gap = rh > 4 ? Math.min(1.5, rh * .14) : 0;
    const r0 = Math.max(0, Math.floor(-t.y / rh)), r1 = Math.min(rows - 1, Math.floor((H - t.y) / rh));
    const a0 = addrOf(r0 * BPR), a1 = addrOf((r1 + 1) * BPR);
    let i = d3.bisector(f => f.a).left(M, a0);
    if (i > 0 && M[i - 1].a + M[i - 1].s > a0) i--;
    const start = i, names = S.labels && rh >= 13;
    for (; i < M.length && M[i].a < a1; i++) {
      const f = M[i];
      ctx.globalAlpha = lit(f) ? 1 : f.st === "l" ? .5 : .12;
      ctx.fillStyle = fill(f);
      spans(f, t, (x, y, w, h) => { if (x < W && x + w > GUT && y < H && y + h > 0) ctx.fillRect(x, y, Math.max(.7, w - (w > 3 ? 1 : 0)), h - gap); });
    }
    ctx.globalAlpha = 1;
    if (rh >= 7) { // where one file ends and the next begins
      ctx.fillStyle = "#ffffff";
      for (let j = Math.max(1, start); j < i; j++) {
        const f = M[j], p = M[j - 1];
        if (f.u && !f.data && p.u !== f.u) { let once = true; spans(f, t, (x, y, w, h) => { if (once) ctx.fillRect(x - 1.5, y - 1, 2, h - gap + 2); once = false; }); }
      }
    }
    if (names) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      const two = rh >= 30;
      for (let j = start; j < i; j++) {
        const f = M[j];
        if (f.data ? !f.name && f.s < 16 : !lit(f)) continue;
        let once = true;
        spans(f, t, (x, y, w, h) => {
          if (!once || w < 40 || x > W || x + w < GUT) return;
          once = false;
          const xx = Math.max(x, GUT) + 5, ww = x + w - xx - 6;
          ctx.fillStyle = textOn(f);
          ctx.font = "600 11px " + MONO;
          ctx.fillText(clip(short(f), ww, 6.7), xx, y + (h - gap) / 2 - (two ? 7 : 0));
          if (two) {
            ctx.globalAlpha = .72; ctx.font = "10px " + MONO;
            const p = pctOf(f), where = !f.data && (j === 0 || M[j - 1].u !== f.u) && f.u ? "▸ " + f.u.key.split("/").pop() + " · " : "";
            ctx.fillText(clip(where + num(f.s) + " B" + (f.st === "s" && p != null ? " · " + down(p) + "%" : ""), ww, 6.1), xx, y + (h - gap) / 2 + 8);
            ctx.globalAlpha = 1;
          }
        });
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      spans(f, t, (x, y, w, h) => ctx.strokeRect(x - .5, y - .5, Math.max(2, w), Math.max(2, h - gap + 1)));
    }
    const lead = S.hover || S.pin;
    if (lead && !lead.data && lead.u && lead.u.runs) { // the whole range of its file
      ctx.fillStyle = "rgba(255,255,255,.22)";
      for (const [lo, hi] of lead.u.runs) spans({ a: lo, s: offOf(hi - 1) - offOf(lo) + 1 }, t, (x, y, w, h) => { if (y < H && y + h > 0) ctx.fillRect(x, y, w, h - gap); });
    }
    // gutter: the library or section each stretch of rows belongs to
    ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, GUT - 2, H);
    ctx.textAlign = "right"; ctx.textBaseline = "middle"; ctx.font = "700 11px " + MONO;
    for (const b of bands) {
      const y0 = Math.max(0, t.y + b.r0 * rh), y1 = Math.min(H, t.y + (b.r1 + 1) * rh);
      if (y1 <= y0) continue;
      ctx.fillStyle = libBy.has(b.name) ? tint(b.name) : pal.dim; ctx.fillRect(GUT - 8, y0 + 1, 3, Math.max(1, y1 - y0 - 2));
      if (y1 - y0 >= 13) ctx.fillText(clip(b.name, GUT - 16, 6.7), GUT - 13, (y0 + y1) / 2);
    }
  }

  const MONO = css("--mono") || "monospace";
  function paintTree(t) {
    const k = t.k, X = x => x * k + t.x, Y = y => y * k + t.y;
    for (const n of leaves) {
      const x = X(n.x0), y = Y(n.y0), w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      ctx.globalAlpha = lit(n.f) ? 1 : .12;
      ctx.fillStyle = fill(n.f);
      const g = w > 4 && h > 4 ? .8 : 0;
      ctx.fillRect(x, y, Math.max(.6, w - g), Math.max(.6, h - g));
    }
    ctx.globalAlpha = 1;
    if (S.labels) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      for (const n of leaves) {
        const w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
        if (w < 52 || h < 13 || !lit(n.f)) continue;
        const x = X(n.x0), y = Y(n.y0);
        if (x > W || y > H || x + w < 0 || y + h < 0) continue;
        ctx.fillStyle = textOn(n.f); ctx.font = "600 11px " + MONO;
        ctx.fillText(clip(short(n.f), w - 9, 6.7), x + 4, y + h / 2 - (h >= 30 ? 6 : 0));
        if (h >= 30) {
          const p = pctOf(n.f);
          ctx.globalAlpha = .72; ctx.font = "10px " + MONO;
          ctx.fillText(clip(n.f.s + " B" + (n.f.st === "s" && p != null ? " · " + down(p) + "%" : ""), w - 9, 6.1), x + 4, y + h / 2 + 8);
          ctx.globalAlpha = 1;
        }
      }
    }
    // file outlines and names, then the libraries' headers
    for (const g of groups) {
      const x = X(g.x0), y = Y(g.y0), w = (g.x1 - g.x0) * k, h = (g.y1 - g.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      if (g.unit) {
        if (w < 5 || h < 5) continue;
        ctx.strokeStyle = "rgba(0,0,0,.75)"; ctx.lineWidth = Math.min(2.5, 1 + k * .15);
        ctx.strokeRect(x, y, w, h);
        if (S.labels && w >= 74 && h >= 22 && w < W * 1.4) {
          const s = clip(g.unit.label.split("/").pop(), w - 14, 6.2), tw = s.length * 6.2 + 9;
          ctx.fillStyle = "rgba(4,6,12,.82)"; ctx.fillRect(x + 1, y + 1, tw, 15);
          ctx.fillStyle = g.unit.on ? "#fff" : "#fff8"; ctx.font = "10px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
          ctx.fillText(s, x + 5, y + 9);
        }
      } else {
        const l = g.lib, head = 17 * k;
        ctx.strokeStyle = tint(l.name); ctx.lineWidth = 1.5; ctx.strokeRect(x, y, w, h);
        ctx.fillStyle = tint(l.name); ctx.font = "700 12px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
        const s = l.name + "  " + down(100 * l.mb / l.bytes, 1) + "%";
        ctx.fillText(clip(s, w - 10, 7.3), Math.max(x, 0) + 6, Math.max(y, 0) + Math.min(head, 17) / 2 + 1);
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f || !f.box) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      ctx.strokeRect(X(f.box.x0), Y(f.box.y0), Math.max(2, (f.box.x1 - f.box.x0) * k), Math.max(2, (f.box.y1 - f.box.y0) * k));
    }
  }
  function hint(t) {
    const z = t.k < 10 ? t.k.toFixed(1) : Math.round(t.k);
    if (S.view === "addr") {
      const r = Math.max(0, Math.floor(-t.y / (RH * t.k)));
      $("#hint").textContent = hex(addrOf(r * BPR)) + " at the top · " + (BPR / 1024) + " KiB a row · " + z + "×";
    } else $("#hint").textContent = "area = bytes · grouped by library and file · " + z + "×";
  }

  function at(ev) {
    const r = cv.getBoundingClientRect(), t = T[S.view];
    const px = ev.clientX - r.left, py = ev.clientY - r.top;
    if (S.view === "tree") {
      const x = (px - t.x) / t.k, y = (py - t.y) / t.k;
      for (const n of leaves) if (x >= n.x0 && x < n.x1 && y >= n.y0 && y < n.y1) return n.f;
      return null;
    }
    if (px < GUT) return null;
    const row = Math.floor((py - t.y) / (RH * t.k)), col = (px - t.x - GUT * t.k) / ((W - GUT) / BPR * t.k);
    if (row < 0 || row >= rows || col < 0 || col >= BPR) return null;
    const a = addrOf(row * BPR + col), i = d3.bisector(f => f.a).right(M, a) - 1;
    return i >= 0 && a < M[i].a + M[i].s ? M[i] : null;
  }
  const DATA = { d: "not the original's yet", e: "linked in, not compared yet", k: "not made yet" };
  function describe(f) {
    if (f.data) return f.ours ? "from source" : DATA[f.st];
    const p = pctOf(f);
    return STATE[f.st] + (f.st === "s" ? (p == null ? ", not scored yet" : ", " + p.toFixed(1) + "% alike" + (f.stale ? " (older score)" : "")) : "");
  }
  cv.addEventListener("pointermove", ev => {
    const f = ev.pointerType === "touch" ? null : at(ev);
    if (f !== S.hover) { S.hover = f; draw(); }
    if (!f) { tip.style.display = "none"; return; }
    const where = f.file ? f.file.replace(/^src\//, "") : f.u ? "probably " + f.u.key : "";
    tip.innerHTML = `<b>${esc(f.name || short(f))}</b><span><em>${hex(f.a)}</em> · ${num(f.s)} bytes · <em>${describe(f)}</em></span>` +
      (where ? `<span>${esc(where)}</span>` : "") + (f.data ? `<span>${esc(f.kind.sec + ", " + f.kind.what)}</span>` : f.st !== "l" ? `<span>${esc(place(f))}</span>` : "") +
      (f.blk && BLK.get(f.blk) ? `<span>in the way: <em>${esc(BLK.get(f.blk).label)}</em></span>` : "");
    tip.style.display = "block";
    tip.style.borderLeftColor = f.st === "m" ? pal.m : f.st === "s" ? pal.s : f.data ? fill(f) : f.st === "l" ? pal.dim : RAMP[0];
    const tw = tip.offsetWidth, th = tip.offsetHeight;
    tip.style.left = Math.max(8, Math.min(innerWidth - tw - 8, ev.clientX + 16)) + "px";
    tip.style.top = (ev.clientY + 20 + th > innerHeight ? ev.clientY - th - 12 : ev.clientY + 20) + "px";
  });
  cv.addEventListener("pointerleave", () => { S.hover = null; tip.style.display = "none"; draw(); });
  cv.addEventListener("click", ev => { const f = at(ev); pin(f && f.st !== "l" ? f : null); });

  function pin(f) {
    S.pin = f;
    const el = $("#detail");
    el.classList.toggle("on", !!f);
    draw();
    if (!f) {
      if (fnHash.test(location.hash)) history.replaceState(null, "", location.pathname + location.search);
      return;
    }
    const p = pctOf(f), b = f.blk && BLK.get(f.blk), note = D.notes && D.notes[f.a], addr = hex(f.a);
    history.replaceState(null, "", "#" + addr); // the address bar is the link to what is pinned
    const link = (href, text) => `<a href="${esc(href)}">${text}</a>`;
    const bits = [
      `<span class="tag ${f.data ? f.ours ? "m" : "u" : f.st}">${f.data ? describe(f) : STATE[f.st]}</span>`,
      `<code>${addr}</code>`, num(f.s) + " bytes", esc(f.data ? f.kind.sec + ", " + f.kind.what : place(f)),
      f.st === "s" ? (p == null ? "not scored yet" : p.toFixed(1) + "% alike" + (f.stale ? " (scored before its file last changed)" : "")) : "",
      f.file ? link(`${GH}/blob/${REF}/${f.file}`, esc(f.file)) : f.u ? "no file yet; its neighbours are in <code>" + esc(f.u.key) + "</code>" : "",
      f.saga ? link("https://github.com/opensagadev/saga/blob/main/src/" + f.saga, "saga has a body") : "",
      f.how && f.st !== "m" && !f.data ? "name from: " + esc(f.how) : "",
    ].filter(Boolean);
    el.innerHTML = `<button class="x" type="button" aria-label="Close">×</button><h4>${esc(f.name || short(f))}</h4>` +
      `<div class="meta">${bits.join(" <span>·</span> ")}</div>` +
      (f.st === "s" ? `<div class="note">${b ? "<b>In the way: " + esc(b.label) + ".</b> " : ""}${note ? esc(note) : "Nobody has written down what is in the way yet."} ` +
        (b ? link(NOTES + b.card, "the compiler notes on it") + " · " : "") + (note ? link(`${GH}/blob/${REF}/brain/fn/${addr.slice(2)}.md`, "its note") : "") + "</div>" : "") +
      '<div class="meta">' + (f.data ? "" : `<button class="copy" type="button" data-c="make brief FUNC=${addr}">make brief FUNC=${addr}</button>`) +
      (f.st !== "m" && !f.data ? `<button class="copy" type="button" data-c="make ${f.st === "s" ? "match" : "new"} FUNC=${addr}">make ${f.st === "s" ? "match" : "new"} FUNC=${addr}</button>` : "") +
      `<button class="copy" type="button" data-c="${esc(location.origin + location.pathname)}#${addr}">copy link</button></div>`;
    $(".x", el).onclick = () => pin(null);
    move(el, { opacity: [0, 1], transform: ["translateY(10px)", "none"] }, { duration: 300, easing: "ease-out" });
    if (f.file) source(f, el);
  }
  // a pinned function's or global's code, fetched from the repository at the commit this page was built from
  const texts = new Map(); // file -> the promise of its text
  const raw = (ref, file) => fetch(`https://raw.githubusercontent.com/${D.repo || "opensagadev/lb1"}/${ref}/${file}`)
    .then(r => r.ok ? r.text() : Promise.reject(new Error(r.status)));
  async function source(f, el) {
    let text = texts.get(f.file);
    if (!text) texts.set(f.file, text = raw(REF, f.file).catch(() => raw("main", f.file)));
    let lines;
    try { lines = (await text).split("\n"); } catch (e) { texts.delete(f.file); return; } // the link to the file is above
    // a function's name is its definition (tools/progress.py), a global's stands in its own. What the compiler wrote has none
    const plain = t => t.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
    if (!f.name || !f.data && !/[ *&]/.test(f.name.split("(")[0])) return;
    const here = f.data ? new RegExp(`^(?!extern|typedef|#|//)\\w[^(;={]*\\b${plain(f.name.split("::").pop())}\\b[^();]*[;={]`, "m")
      : new RegExp("^[ \\t]*" + f.name.split(" ").map(plain).join("\\s+") + "\\s*[;{]", "gm");
    const text0 = lines.join("\n"), all = f.data ? [here.exec(text0)].filter(Boolean) : [...text0.matchAll(here)];
    const at = all.find(m => m[0].endsWith("{")) || all[0];
    if (!at || S.pin !== f) return;
    let from = text0.slice(0, at.index).split("\n").length - 1;
    // to the brace that closes it (or the ; of a bare declaration), with the comment above it
    let to = from, depth = 0, opened = false;
    while (from > 0 && lines[from - 1].startsWith("//")) from--;
    while (to < lines.length) {
      const code = lines[to++].replace(/"(\\.|[^"\\])*"|'(\\.|[^'\\])*'|\/\/.*/g, "");
      for (const c of code) if (c === "{") { depth++; opened = true; } else if (c === "}") depth--;
      if (opened ? depth <= 0 : (f.data ? /;\s*$/ : /\)\s*(const)?\s*;\s*$/).test(code)) break;
    }
    while (to > from + 1 && !lines[to - 1].trim()) to--;
    $(".src", el)?.remove();
    el.insertAdjacentHTML("beforeend", `<div class="src"><pre><code>${esc(lines.slice(from, to).join("\n"))}</code></pre>` +
      `<a href="${esc(`${GH}/blob/${REF}/${f.file}#L${from + 1}-L${to}`)}">these lines on GitHub ↗</a></div>`);
  }
  document.addEventListener("click", ev => {
    const b = ev.target.closest(".copy");
    if (!b || !navigator.clipboard) return;
    navigator.clipboard.writeText(b.dataset.c).then(() => { b.classList.add("ok"); setTimeout(() => b.classList.remove("ok"), 900); });
  });

  // fly to a rectangle of the current view's unzoomed layout
  function fly(x0, y0, x1, y1, most) {
    const left = S.view === "addr" ? GUT : 0;
    const k = Math.max(1, Math.min(most || KMAX, .88 * Math.min((W - left) / Math.max(1e-6, x1 - x0), H / Math.max(1e-6, y1 - y0))));
    const t = d3.zoomIdentity.translate(left / 2 + W / 2 - k * (x0 + x1) / 2, H / 2 - k * (y0 + y1) / 2).scale(k);
    sel.transition().duration(calm ? 0 : 850).ease(d3.easeCubicInOut).call(zoom.transform, t);
  }
  function flyTo(thing) { // a function, a unit or a library
    if (S.view === "tree") { const b = thing.box; if (b) fly(b.x0, b.y0, b.x1, b.y1, thing.a ? 60 : KMAX); return; }
    const fns = thing.a != null ? [thing] : thing.fns || thing.units.flatMap(u => u.fns);
    if (!fns.length) return;
    const lo = offOf(d3.min(fns, f => f.a)), hi = d3.max(fns, f => offOf(f.a) + f.s);
    const r0 = Math.floor(lo / BPR), r1 = Math.floor((hi - 1) / BPR), px = (W - GUT) / BPR;
    if (thing.a != null && r0 === r1) { const w = Math.max(thing.s * px, 4); fly(GUT + (lo % BPR) * px - w, r0 * RH - RH * 2, GUT + (lo % BPR) * px + 2 * w, (r1 + 1) * RH + RH * 2, 160); } else fly(GUT, r0 * RH, W, (r1 + 1) * RH, 40);
  }

  // --- controls ----------------------------------------------------------------------
  function seg(id, set) {
    const el = $(id), pill = $(".pill", el);
    const place = (animate) => {
      const b = $("button.on", el);
      const from = { left: pill.style.left, width: pill.style.width };
      const to = { left: b.offsetLeft + "px", width: b.offsetWidth + "px" };
      Object.assign(pill.style, to);
      if (animate) move(pill, [from, to], { duration: 350, easing: "cubic-bezier(.3, 1.35, .5, 1)" });
    };
    el.addEventListener("click", ev => {
      const b = ev.target.closest("button");
      if (!b || b.classList.contains("on")) return;
      $$("button", el).forEach(x => x.classList.toggle("on", x === b));
      place(true); set(b.dataset.v);
    });
    place(false);
    return place;
  }
  const places = [
    seg("#view", v => {
      S.view = v; S.hover = null; if (v === "tree") treemap(); sel.call(zoom.transform, T[v]); legend(); draw(); move(cv, { opacity: [.2, 1] }, { duration: 350 });
    }),
    seg("#mode", v => { S.mode = v; legend(); draw(); }),
  ];
  $("#labels").onchange = e => { S.labels = e.target.checked; draw(); };
  $("#zi").onclick = () => sel.transition().duration(250).call(zoom.scaleBy, 1.8);
  $("#zo").onclick = () => sel.transition().duration(250).call(zoom.scaleBy, 1 / 1.8);
  $("#zr").onclick = () => sel.transition().duration(500).call(zoom.transform, d3.zoomIdentity);

  const states = new Set(F.map(f => f.st)); // the legend names only what is on the map
  function legend() {
    const k = (c, t) => `<span><i style="background:${c}"></i>${t}</span>`;
    const lib = k(pal.l, "library code, not counted");
    if (S.view === "addr") {
      $("#legend").innerHTML = k(RAMP[100], "code, matched") + (done ? "" : k(RAMP[0], "code, to do")) + k(pal.ours, "data from source") + k(pal.d, "data, not the same yet") +
        k(pal.e, "Microsoft's and NVIDIA's libraries, not compared yet") + k(pal.k, "resources and what the linker makes") + k(pal.bg, "padding");
      return;
    }
    $("#legend").innerHTML = done ? k(RAMP[100], "matched") + lib : S.mode === "match"
      ? `<span>0%<span class="ramp" style="background:linear-gradient(90deg,${d3.range(0, 101, 10).map(i => RAMP[i]).join(",")})"></span>100% identical</span>` +
        (C.stub ? k("repeating-linear-gradient(135deg,#b8860b 0 3px,#5c4300 3px 5px)", "stub, not scored yet") : "") + lib
      : [["m", "matched"], ["s", "stub: written, not exact"], ["n", "to do, has a name"], ["u", "to do"]]
        .filter(([st]) => states.has(st)).map(([st, t]) => k(pal[st], t)).join("") + lib;
  }

  // search: a name, a file or an address
  const q = $("#q");
  function search() {
    const s = q.value.trim().toLowerCase();
    if (!s) { S.hits = null; $("#qn").textContent = ""; draw(); return []; }
    const h = /^(0x)?[0-9a-f]{4,8}$/.test(s) ? s.replace(/^0x/, "").replace(/^0+/, "") : null;
    const hits = (S.view === "tree" ? F : M).filter(f => f.st !== "l" && ((f.name && f.name.toLowerCase().includes(s)) || (f.u && f.u.key.toLowerCase().includes(s)) ||
      (h && f.a.toString(16).startsWith(h))));
    S.hits = new Set(hits);
    $("#qn").textContent = num(hits.length) + " found";
    draw();
    return hits;
  }
  q.addEventListener("input", search);
  q.addEventListener("keydown", e => {
    if (e.key !== "Enter") return;
    const hits = search().filter(f => !f.u || f.u.on);
    if (hits.length) { flyTo(hits[0]); pin(hits[0]); }
  });

  // the file tree
  const files = $("#files");
  const pc = (a, b) => b ? down(100 * a / b) + "%" : "";
  const bar = x => `<span class="bar"><u style="width:${(100 * x.mb / x.bytes).toFixed(1)}%"></u><u style="width:${(100 * x.sb / x.bytes).toFixed(1)}%"></u></span>`;
  const ranges = u => !u.runs ? "" : `<span class="r"${u.runs.length > 1 ? ` title="${u.runs.map(span).join("\n")}"` : ""}>` +
    (u.runs.length > 1 ? u.runs.length + " ranges, " + span([u.runs[0][0], u.runs[u.runs.length - 1][1]]) : span(u.runs[0])) + "</span>";
  files.innerHTML = libs.map((l, i) => `<details open><summary><input type="checkbox" checked data-l="${i}" aria-label="${esc(l.name)}"><span class="n" data-l="${i}" style="color:${tint(l.name)}">${esc(l.name)}</span><span class="p">${pc(l.mb, l.bytes)}</span>${bar(l)}</summary>` +
    l.units.map(u => `<label class="f" title="${esc(u.key)}${u.guess ? " (by its neighbours)" : ""}"><input type="checkbox" checked data-u="${units.indexOf(u)}"><span class="n" data-u="${units.indexOf(u)}">${esc(u.label)}</span><span class="p">${pc(u.mb, u.bytes)}</span>${bar(u)}${ranges(u)}</label>`).join("") + "</details>").join("");
  function sync() {
    all = units.every(u => u.on);
    $$("input[data-u]", files).forEach(c => c.checked = units[c.dataset.u].on);
    $$("input[data-l]", files).forEach(c => { const us = libs[c.dataset.l].units, n = us.filter(u => u.on).length; c.checked = n > 0; c.indeterminate = n > 0 && n < us.length; });
    draw();
  }
  files.addEventListener("change", e => {
    const c = e.target;
    if (c.dataset.u) units[c.dataset.u].on = c.checked;
    if (c.dataset.l) libs[c.dataset.l].units.forEach(u => u.on = c.checked);
    sync();
  });
  files.addEventListener("click", e => {
    const n = e.target.closest("span.n");
    if (!n) return;
    e.preventDefault();
    const thing = n.dataset.u ? units[n.dataset.u] : libs[n.dataset.l];
    (thing.units || [thing]).forEach(u => u.on = true);
    sync(); flyTo(thing);
  });
  $("#all").onclick = () => { units.forEach(u => u.on = true); sync(); };
  $("#none").onclick = () => { units.forEach(u => u.on = false); sync(); };
  $("#fq").addEventListener("input", e => {
    const s = e.target.value.trim().toLowerCase();
    $$(".f", files).forEach(el => el.classList.toggle("hide", !!s && !el.title.toLowerCase().includes(s)));
  });
  const toMap = () => $("#map").scrollIntoView(); // from further down the page

  // one filter at a time: the stubs of a blocker, or the functions of an area
  const chip = $("#chip");
  function filter(blk, area) {
    S.blk = blk; S.area = area;
    chip.classList.toggle("on", blk != null || area != null);
    if (blk) $("span", chip).textContent = "stubs: " + BLK.get(blk).label;
    if (area != null) {
      const [name, , nf, nm] = AREA[area];
      $("span", chip).textContent = name + ": " + (nf > nm ? num(nf - nm) + " of " + num(nf) + " functions left" : num(nf) + " functions, all matched");
    }
    $$(".blk").forEach(el => el.classList.toggle("on", el.dataset.b === blk));
    $$("#areas .area").forEach(el => el.classList.toggle("on", +el.dataset.a === area));
    draw();
  }
  $("button", chip).onclick = () => filter(null, null);

  // --- the climb: how the whole file got here -------------------------------------------------
  function chart() {
    const svg = d3.select("#chart"), w = $("#chart").clientWidth, h = w < 560 ? 300 : 470, m = { t: 16, r: 18, b: 28, l: 40 };
    let hist = (D.history || []).map(r => ({ t: r[0], p: 100 * (r[3] + (r[5] || 0)) / exeSize, code: 100 * r[3] / D.total }));
    svg.selectAll("*").remove();
    if (hist.length < 2) { svg.append("text").attr("x", 12).attr("y", 30).attr("fill", pal.dim).text("No history in this build (a shallow clone)."); return; }
    let hi = 0;
    hist.forEach(d => { d.t = hi = Math.max(hi, d.t); });
    hist.push({ t: Math.max(hi, made), p: exeAt, code: D.pct });
    // one step per sampled commit, not per day: the work came in bursts
    const x = d3.scaleLinear().domain([0, hist.length - 1]).range([m.l, w - m.r]);
    const days = [];
    hist.forEach((d, i) => {
      d.i = i; d.day = when(d.t, { month: "short", day: "numeric" });
      if (!i || d.day !== hist[i - 1].day) days.push(d);
    });
    let edge = -1e9;
    const ticks = days.filter(d => x(d.i) - edge >= 58 && (edge = x(d.i), true));
    const y = d3.scaleLinear().domain([0, 100]).range([h - m.b, m.t]);
    svg.attr("viewBox", `0 0 ${w} ${h}`);
    svg.append("defs").html(`<linearGradient id="fade" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="${pal.accent}" stop-opacity=".45"/><stop offset="1" stop-color="${pal.accent}" stop-opacity="0"/></linearGradient>`);
    svg.append("g").attr("class", "grid").selectAll("line").data(y.ticks(5)).join("line").attr("x1", m.l).attr("x2", w - m.r).attr("y1", y).attr("y2", y);
    svg.append("g").attr("class", "axis").attr("transform", `translate(0,${h - m.b})`).call(d3.axisBottom(x).tickValues(ticks.map(d => d.i)).tickFormat(i => hist[i].day).tickSizeOuter(0));
    svg.append("g").attr("class", "axis").attr("transform", `translate(${m.l},0)`).call(d3.axisLeft(y).ticks(5).tickFormat(d => d + "%").tickSize(0).tickPadding(8)).select(".domain").remove();
    const X = d => x(d.i);
    svg.append("path").attr("class", "area").attr("d", d3.area().x(X).y0(y(0)).y1(d => y(d.p)).curve(d3.curveStepAfter)(hist));
    svg.append("path").attr("class", "line code").attr("d", d3.line().x(X).y(d => y(d.code)).curve(d3.curveStepAfter)(hist));
    const line = svg.append("path").attr("class", "line").attr("d", d3.line().x(X).y(d => y(d.p)).curve(d3.curveStepAfter)(hist));
    return line.node();
  }
  // --- areas ---------------------------------------------------------------
  $("#areas").innerHTML = AREA.map(([name, what, nf, nm, bytes, mb, sb], i) => nf ?
    `<div class="area" data-a="${i}" tabindex="0" role="button"><b>${esc(name)}<small>${esc(what)}</small></b>` +
    `<div class="stack"><u data-w="${(100 * mb / bytes).toFixed(2)}"></u><u data-w="${(100 * sb / bytes).toFixed(2)}"></u></div>` +
    `<div class="pc">${down(100 * mb / bytes, 1)}%<small>${num(nm)} of ${num(nf)}</small></div></div>` : "").join("") +
    '<p class="sub" style="margin:12px 6px 0;font-size:13px">Click an area to see its functions on the map. Sorted file by file, by name or by what its functions do, so it is rough: code in a mixed or unknown file, or in none, sits in the last row.</p>';
  function pickArea(e) {
    const el = e.target.closest(".area");
    if (!el) return;
    const i = +el.dataset.a;
    filter(null, S.area === i ? null : i);
    if (S.area != null) toMap();
  }
  $("#areas").addEventListener("click", pickArea);
  $("#areas").addEventListener("keydown", e => {
    if (e.key !== "Enter" && e.key !== " ") return;
    e.preventDefault(); pickArea(e);
  });
  // --- what is left, part by part; the latest changes -----------------------------------------
  $("#road").innerHTML = D.exe.steps.map(([name, what, ours, size]) =>
    `<div class="area"><b>${esc(name)}<small>${esc(what)}</small></b><div class="stack"><u data-w="${(100 * ours / size || 0).toFixed(2)}"></u></div>` +
    `<div class="pc">${down(100 * ours / size || 0, 1)}%<small>${kb(ours)} of ${kb(size)}</small></div></div>`).join("") +
    `<div class="area goal"><b>The same file<small>the exe we build has the original's SHA-256</small></b><div class="pair">${[["Steam", exeDone === exeSize], ["GOG", gog[0] === gog[1]]]
      .map(([name, same]) => `<span class="tag ${same ? "m" : "u"}">${name}: ${same ? "yes" : "not yet"}</span>`).join("")}</div></div>`;
  const inGog = new Map(D.exe.gog.areas.map(r => [r[0] + "\t" + r[1], r]));
  const share = r => r ? down(100 * r[3] / r[2] || 0, 1) + "%" : "–";
  $("#filetable").innerHTML = '<table class="tbl"><thead><tr><th>Section</th><th>Holds</th><th>Bytes</th><th>Steam</th><th>GOG</th></tr></thead><tbody>' +
    D.exe.areas.map(r => `<tr><td>${esc(r[0])}</td><td>${esc(r[1])}</td><td>${num(r[2])}</td><td>${share(r)}</td><td>${share(inGog.get(r[0] + "\t" + r[1]))}</td></tr>`).join("") +
    "</tbody></table>";

  const rel = new Intl.RelativeTimeFormat(undefined, { numeric: "auto" });
  const ago = t => { // as of now, not of the build: the page may have been up for a while
    const h = Math.max(0, (Date.now() / 1000 - t) / 3600);
    return h < 1 ? rel.format(-Math.round(h * 60), "minute") : h < 24 ? rel.format(-Math.round(h), "hour") : h < 24 * 45 ? rel.format(-Math.round(h / 24), "day") : when(t, { month: "short", year: "numeric" });
  };
  $("#recent").innerHTML = (D.changes || []).map(([t, sha, pr, who, models, what]) => {
    const [, area, text] = what.match(/^([\w.\/-]+): (.+)$/) || [null, "", what];
    const link = pr ? `<a href="${GH}/pull/${pr}">#${pr}</a>` : `<a href="${GH}/commit/${esc(sha)}">${esc(sha.slice(0, 7))}</a>`;
    return `<div class="rec"><b><time datetime="${new Date(t * 1000).toISOString()}" title="${esc(when(t, { dateStyle: "medium", timeStyle: "short" }))}">${esc(ago(t))}</time></b>` +
      `<div><span>${area ? `<code>${esc(area)}</code> ` : ""}${esc(text)}</span><small>${link} · ${esc(who)}${models.length ? " with " + models.map(esc).join(", ") : ""}</small></div></div>`;
  }).join("") || '<p class="sub">No history in this build.</p>';
  const week = (D.history || []).filter(r => r[0] <= made - 7 * 86400 && r[5] != null).pop();
  if (week) {
    const up = exeAt - 100 * (week[3] + week[5]) / exeSize;
    $("#trend").textContent = up >= .01 ? "Up " + up.toFixed(2) + " points in a week." : "";
  }

  // --- credits: who did it ---------------------------------------------------------------------
  const people = D.people || [], bots = D.machines || [];
  const pay = D.credits || [];
  $("#board").innerHTML = pay.length ? '<h3>Matched, by who opened the pull request</h3><table class="tbl"><thead><tr><th>Who</th><th>Functions</th><th>Bytes</th><th>Written with</th></tr></thead><tbody>' +
    pay.map(([who, login, n, b, models]) => `<tr><td>${login ? `<a href="https://github.com/${encodeURIComponent(login)}">${esc(who)}</a>` : esc(who)}</td><td>${num(n)}</td><td>${num(b)}</td><td>${models.map(esc).join(", ")}</td></tr>`).join("") +
    '</tbody></table><p class="sub" style="margin:12px 0 0;font-size:13px">Only merged work whose functions still match counts, credited to whoever opened the pull request; the models are the ones its commits name in Co-Authored-By or Generated-by lines. Attempts are not counted.</p>' : "";
  const src = D.sources || [];
  if (src.length) $("#board").insertAdjacentHTML("beforeend", '<h3>Whose code it was first</h3><table class="tbl"><thead><tr><th>Source</th><th>Functions</th><th>Bytes</th></tr></thead><tbody>' +
    src.map(([name, url, n, b]) => `<tr><td><a href="${esc(url)}">${esc(name)}</a></td><td>${num(n)}</td><td>${num(b)}</td></tr>`).join("") +
    '</tbody></table><p class="sub" style="margin:12px 0 0;font-size:13px">The first row counts functions whose pull request says they were ported from saga or saga-pc; the second is libogg and libvorbis, built from the upstream Xiph source. These are also credited to whoever opened the pull request above.</p>');
  $("#crew").innerHTML = (people.length ? '<h3>Contributors</h3><div class="wall">' + people.map(([login, id, n]) =>
    `<a class="who" href="https://github.com/${encodeURIComponent(login)}"><img src="https://avatars.githubusercontent.com/u/${+id}?s=128&amp;v=4" width="56" height="56" loading="lazy" alt="">` +
    `<b>${esc(login)}</b><small>${num(n)} commit${n === 1 ? "" : "s"}</small></a>`).join("") + "</div>" : "") +
    (bots.length ? '<p class="bots"><span>Commits co-written with</span>' + bots.map(([name, n]) => `<i>${esc(name)} <small>${num(n)}</small></i>`).join("") + "</p>" : "");

  // --- stubs: what is in the way ---------------------------------------------------------------
  const tally = d3.rollups(F.filter(f => f.st === "s"), v => ({ n: v.length, b: d3.sum(v, f => f.s) }), f => f.blk || "none").sort((a, b) => b[1].n - a[1].n);
  const most = d3.max(tally, d => d[1].n) || 1;
  $("#stubsub").innerHTML = `<b>${num(C.stub)}</b> ${C.stub === 1 ? "function is" : "functions are"} written but not byte-identical yet. ${C.stub === 1 ? "Its note" : "Their notes"} in <a href="${GH}/tree/${REF}/brain/fn">brain/fn</a> ${C.stub === 1 ? "says" : "say"} what is in the way, and this counts them. Work a habit out once, write it up in the <a href="${NOTES}README.md">compiler notes</a>, and the stubs in its row are worth another try. Click a row to see its stubs on the map.`;
  $("#blks").innerHTML = tally.map(([code, v]) => {
    const b = BLK.get(code) || { label: code, card: "README.md" };
    return `<div class="blk" data-b="${esc(code)}"><div><b>${esc(b.label)}</b><small><a href="${NOTES}${b.card}">${esc(b.card)}</a></small></div>` +
      `<div class="barw"><u data-w="${(100 * v.n / most).toFixed(1)}"></u></div><div class="n">${num(v.n)} <small>${kb(v.b)}</small></div></div>`;
  }).join("");
  $("#blks").addEventListener("click", e => {
    const el = e.target.closest(".blk");
    if (!el || e.target.closest("a")) return;
    filter(S.blk === el.dataset.b ? null : el.dataset.b, null);
    if (S.blk) toMap();
  });

  // --- start here ---------------------------------------------------------------------------------
  $("#next").innerHTML = (D.next || []).map(([a, effort, why]) => {
    const f = byAddr.get(a);
    return f ? `<div class="next"><span class="tag ${esc(effort)}">${esc(effort)}</span><div><b title="${esc(f.name || "")}"><a href="#${hex(a)}">${esc(short(f))}</a></b><small>${hex(a)} · ${num(f.s)} bytes · ${esc(why)}</small></div>` +
      `<button class="copy" type="button" data-c="make ${f.st === "s" ? "match" : "new"} FUNC=${hex(a)}">make ${f.st === "s" ? "match" : "new"} FUNC=${hex(a)}</button></div>` : "";
  }).join("") || '<p class="sub">Nothing is ready right now.</p>';

  // Nothing left to match: what asks for matches gives way to what asks for cleanup (#560).
  if (!C.stub) $$("#stubs, nav a[href='#stubs'], [data-stubs]").forEach(el => el.remove());
  $$(done ? "[data-open]" : "[data-done]").forEach(el => el.remove());
  $$("[data-done]").forEach(el => el.hidden = false);
  if (done) $("#mode").remove(); // match % and status colour a finished map the same

  // --- reveals, resize ----------------------------------------------------------------------------------
  const grow = el => $$("u[data-w]", el).forEach((u, i) => {
    u.style.width = u.dataset.w + "%";
    move(u, { width: ["0%", u.style.width] }, { duration: 900, delay: 40 * i, easing: EASE, fill: "backwards" });
  });
  let drawn = false;
  const seen = el => {
    el.classList.add("in");
    grow(el);
    if (el.contains($("#chart")) && !drawn) {
      drawn = true;
      const p = chart();
      if (p && !calm) { const n = p.getTotalLength(); p.style.strokeDasharray = n; move(p, { strokeDashoffset: [n, 0] }, { duration: 1800, easing: "ease-in-out" }); }
    }
  };
  const io = new IntersectionObserver(es => es.forEach(e => { if (e.isIntersecting) { io.unobserve(e.target); seen(e.target); } }), { rootMargin: "0px 0px -8% 0px" });
  $$(".reveal").forEach(el => io.observe(el));
  const nav = $(".top nav"); // a strip that scrolls sideways on a phone: keep the current section's link in it
  const spy = new IntersectionObserver(es => es.forEach(e => {
    if (e.isIntersecting) $$("a", nav).forEach(a => {
      const on = a.getAttribute("href") === "#" + e.target.id;
      a.classList.toggle("on", on);
      if (on) nav.scrollTo({ left: a.offsetLeft - nav.offsetLeft - 24, behavior: calm ? "auto" : "smooth" });
    });
  }), { rootMargin: "-45% 0px -50% 0px" });
  $$("main section").forEach(s => spy.observe(s));

  function resize() {
    layout();
    T.addr = T.tree = d3.zoomIdentity;
    sel.call(zoom.transform, d3.zoomIdentity);
    if (drawn) chart();
    places.forEach(p => p(false));
    paint();
  }
  palette(); legend(); resize();
  if (document.fonts && document.fonts.ready) document.fonts.ready.then(() => places.forEach(p => p(false)));
  let timer;
  new ResizeObserver(() => { clearTimeout(timer); timer = setTimeout(() => { if (stage.clientWidth && (Math.round(stage.clientWidth) !== W || Math.round(stage.clientHeight) !== H)) resize(); }, 120); }).observe(stage);
  // lb1.dev/#exe, which the README links to, is the map of the exe;
  // lb1.dev/#0x006dc300 is what is at that address, pinned on it
  function fromHash() {
    if (location.hash === "#exe") { $('#view [data-v="addr"]').click(); toMap(); return; }
    if (!fnHash.test(location.hash)) return;
    const a = parseInt(location.hash.slice(1), 16), f = M.findLast(f => a >= f.a && a < f.a + f.s);
    if (!f || f.st === "l") return;
    if (f.data) $('#view [data-v="addr"]').click();
    filter(null, null);
    if (f.u) f.u.on = true;
    sync();
    flyTo(f); pin(f);
    $("#detail").scrollIntoView({ block: "center" }); // the code arrives under it, the map stays above
  }
  addEventListener("hashchange", fromHash); fromHash();
  // a section link jumped before the lists above it were filled: jump again
  if (/^#[a-z]+$/.test(location.hash) && location.hash !== "#exe") $(location.hash)?.scrollIntoView({ behavior: "instant" });
  // a link to the function already in the address bar changes no hash
  document.addEventListener("click", e => {
    const a = e.target.closest('a[href^="#0x"]');
    if (a && a.hash === location.hash) { e.preventDefault(); fromHash(); }
  });
})();
