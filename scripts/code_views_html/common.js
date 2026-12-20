// Shared by every page. D is the data object that code_views.py writes before this script:
// one array per property, indexed by function.
const COUNT = D.addr.length;
const ALL = Array.from({length: COUNT}, (_, i) => i);
const MATCHED = 0, DRAFT = 3;
const STATUS_LABELS = ['Matched', 'Not matched, in a C unit', 'Not matched, assembly',
  'Not matched, draft in the notes file'];
const STATUS_COLORS = ['#338ced', '#00a888', '#7a7a7a', '#e76624'];
const GROUP_COLORS = ['#338ced', '#e76624', '#00a888', '#d28e05', '#e24d8b', '#0aac23', '#9887ef',
  '#eb6263', '#c4c4c4', '#6a6a6a'];
const HAS_NOTES = 'blockers' in D;
const STATUSES = HAS_NOTES ? [0, 1, 2, 3] : [0, 1, 2];
const OPEN_STATUSES = STATUSES.slice(1);
const OPEN = ALL.filter(i => D.status[i] !== MATCHED);

// The notes file's blockers, biggest first. Past seven, they share a colour with "no blocker".
const blockerColor = k => k < D.blockers.length - 1 && k < 7 ? GROUP_COLORS[k] : '#7a7a7a';

// The other direction of D.calls and D.links.
function reverse(lists) {
  const back = ALL.map(() => []);
  lists.forEach((list, i) => list.forEach(j => back[j].push(i)));
  return back;
}
const CALLERS = reverse(D.calls), LINKED_FROM = reverse(D.links);
const smallAndWide = i => D.status[i] !== MATCHED && D.size[i] < D.smallBytes &&
  CALLERS[i].length >= D.wideCallers && !D.handwritten[i];

const $ = id => document.getElementById(id);
const sum = values => values.reduce((a, b) => a + b, 0);
const bytesOf = list => sum(list.map(i => D.size[i]));
const esc = text => String(text).replace(/[&<>"]/g,
  c => ({'&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;'})[c]);
const number = n => Math.round(n).toLocaleString('en-US');
const percent = (part, whole) => whole ? (100 * part / whole).toFixed(1) + '%' : '';
const shortBytes = n => n >= 1e6 ? (n / 1e6).toFixed(2) + ' MB'
  : n >= 1e3 ? (n / 1e3).toFixed(1) + ' kB' : Math.round(n) + ' B';
const hex = addr => '0x' + addr.toString(16).toUpperCase().padStart(8, '0');
const explorerUrl = i => 'explorer.html#' + D.addr[i].toString(16);
const funcLink = i => `<a href="${explorerUrl(i)}">${esc(D.name[i])}</a>`;
const plural = (n, word) => `${number(n)} ${word}${n === 1 ? '' : 's'}`;
const swatch = color => `<span class="swatch" style="background:${color}"></span>`;
const legend = (labels, colors) =>
  labels.map((label, k) => `<span>${swatch(colors[k])}${esc(label)}</span>`).join('');
const statusLegend = list =>
  legend(list.map(s => STATUS_LABELS[s]), list.map(s => STATUS_COLORS[s]));

// A table from a header and rows of cells. Columns named in `text` are left-aligned.
function table(header, rows, text = []) {
  const align = k => text.includes(header[k]) ? ' class="text"' : '';
  const row = (tag, cells) =>
    `<tr>${cells.map((cell, k) => `<${tag}${align(k)}>${cell}</${tag}>`).join('')}</tr>`;
  return `<table>${row('th', header)}${rows.map(cells => row('td', cells)).join('')}</table>`;
}

function svgNode(parent, tag, attributes, text) {
  const node = document.createElementNS('http://www.w3.org/2000/svg', tag);
  for (const key in attributes) node.setAttribute(key, attributes[key]);
  if (text !== undefined) node.textContent = text;
  parent.appendChild(node);
  return node;
}

// Size a canvas for the screen's pixel density and return its context, in CSS pixels.
function sizeCanvas(canvas, width, height) {
  const ratio = devicePixelRatio || 1;
  canvas.width = width * ratio;
  canvas.height = height * ratio;
  canvas.style.width = width + 'px';
  canvas.style.height = height + 'px';
  const ctx = canvas.getContext('2d');
  ctx.setTransform(ratio, 0, 0, ratio, 0, 0);
  ctx.font = '11px system-ui, sans-serif';
  return ctx;
}
const innerWidthOf = node => node.parentElement.clientWidth - 28;   // .card's padding

const tip = document.createElement('div');
tip.id = 'tip';
document.body.appendChild(tip);
function showTip(html, event) {
  tip.innerHTML = html;
  tip.style.display = 'block';
  const below = event.clientY + 14;
  tip.style.left = Math.min(event.clientX + 14, innerWidth - tip.offsetWidth - 8) + 'px';
  tip.style.top = (below + tip.offsetHeight > innerHeight
    ? event.clientY - tip.offsetHeight - 10 : below) + 'px';
}
function hideTip() { tip.style.display = 'none'; }

const PLACED_BY = {'neighbours': 'from its neighbours in the ELF', 'name': 'from its name',
  'retail vtable': 'from a retail vtable', 'progress/ table': 'from a table in progress/'};
function groupText(i) {
  const from = PLACED_BY[D.basis[i]];
  return from ? `${D.groups[D.group[i]]} (${from})` : 'subsystem not known';
}

// What every page says about one function, as lines of HTML.
function describe(i) {
  const lines = [`${hex(D.addr[i])}, ${plural(D.size[i], 'byte')}, height ${D.height[i]}`,
    `called by ${plural(CALLERS[i].length, 'function')}, calls ${number(D.calls[i].length)}`,
    STATUS_LABELS[D.status[i]] + (D.unit[i] ? `: ${esc(D.unit[i])}` : ''), esc(groupText(i))];
  if (D.slots[i]) lines.push(`in ${plural(D.slots[i], 'function table slot')}`);
  if (D.indirect[i]) lines.push(`${plural(D.indirect[i], 'indirect call')}, target not shown`);
  if (D.handwritten[i]) lines.push('the split marks it as hand-written assembly');
  if (HAS_NOTES && D.status[i] !== MATCHED) {
    if (D.countDiff[i]) lines.push(`count_diff.py: ${esc(D.countDiff[i])}`);
    lines.push(esc(D.blockers[D.blocker[i]]) + (D.note[i] ? ': ' + esc(D.note[i]) : ''));
  }
  return lines;
}
const funcTip = i => `<b>${esc(D.name[i])}</b><br><i>${describe(i).join('<br>')}</i>`;

// Tooltip and click for canvases: `find(x, y)` returns a function's index, or -1.
function hoverFunctions(canvas, find) {
  const at = event => {
    const box = canvas.getBoundingClientRect();
    return find(event.clientX - box.left, event.clientY - box.top);
  };
  canvas.addEventListener('mousemove', event => {
    const i = at(event);
    canvas.style.cursor = i >= 0 ? 'pointer' : 'default';
    if (i >= 0) showTip(funcTip(i), event); else hideTip();
  });
  canvas.addEventListener('mouseleave', hideTip);
  canvas.addEventListener('click', event => {
    const i = at(event);
    if (i >= 0) location.href = explorerUrl(i);
  });
}
// Index of the point [x, y, function] nearest to x, y, within `reach` pixels, or -1.
function nearest(points, x, y, reach) {
  let found = -1, best = reach * reach;
  for (const [px, py, i] of points) {
    const distance = (px - x) ** 2 + (py - y) ** 2;
    if (distance < best) { best = distance; found = i; }
  }
  return found;
}
// Same small offset for a function on every draw, so equal counts don't hide each other.
const jitter = i => ((Math.imul(D.addr[i], 2654435761) >>> 0) / 2 ** 32 - 0.5);

// Horizontal stacked bars: rows of {label, parts: [{value, color, tip, click}], note}.
function stackedBars(svg, rows, {rowHeight, left, right, format}) {
  svg.innerHTML = '';
  const width = svg.parentElement.clientWidth - left - right;
  const bottom = rows.length * rowHeight;
  svg.setAttribute('height', bottom + 22);
  const max = Math.max(1, ...rows.map(row => sum(row.parts.map(part => part.value))));
  for (let tick = 0; tick <= 4; tick++) {
    const x = left + width * tick / 4;
    svgNode(svg, 'line', {x1: x, x2: x, y1: 0, y2: bottom, stroke: tick ? '#303030' : '#474747'});
    svgNode(svg, 'text', {x, y: bottom + 16, 'text-anchor': tick ? 'middle' : 'start'},
      format(max * tick / 4));
  }
  rows.forEach((row, r) => {
    const middle = (r + 0.5) * rowHeight, thick = Math.min(18, rowHeight - 3);
    svgNode(svg, 'text', {x: left - 6, y: middle + 4, 'text-anchor': 'end'}, row.label);
    let x = left;
    for (const part of row.parts) {
      if (!part.value) continue;
      const length = width * part.value / max;
      const bar = svgNode(svg, 'rect', {x, y: middle - thick / 2, height: thick, rx: 1,
        width: Math.max(1, length - 1), fill: part.color});
      bar.addEventListener('mousemove', event => showTip(part.tip, event));
      bar.addEventListener('mouseleave', hideTip);
      if (part.click) { bar.style.cursor = 'pointer'; bar.addEventListener('click', part.click); }
      x += length;
    }
    svgNode(svg, 'text', {x: x + 6, y: middle + 4}, row.note);
  });
}
