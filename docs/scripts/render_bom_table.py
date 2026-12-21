"""Convert GitBuilding's generated index_BOM.html list into a clean HTML table."""

import csv
import html
import re
from pathlib import Path

CATEGORY_LABELS = {
    "electronics": "Electronics & Modules",
    "printedpart": "3D Printed Parts",
    "fastener": "Fasteners & Mechanical Parts",
    "material": "Prototyping Materials",
    "tool": "Tools",
}

# Text of the starter-example TODO in electronics-software.md
STARTER_TODO = "(TODO: Replace or expand this starter example"

CATEGORY_ORDER = [
    "electronics",
    "printedpart",
    "fastener",
    "material",
    "tool",
]


def main() -> None:
    site_dir = Path("_site")
    bom_html_path = site_dir / "index_BOM.html"
    bom_csv_path = site_dir / "index_BOM.csv"

    if not bom_html_path.exists() or not bom_csv_path.exists():
        print("index_BOM.html or index_BOM.csv not found; skipping BOM table render.")
        return

    bom_html = bom_html_path.read_text(encoding="utf-8")

    # Map part display name -> Parts/*.html link from GitBuilding's generated HTML
    part_links: dict[str, str] = {}
    for href, label in re.findall(
        r'<a[^>]*class="bom"[^>]*href="([^"]+)"[^>]*>([^<]+)</a>',
        bom_html,
        flags=re.IGNORECASE,
    ):
        part_links[html.unescape(label.strip())] = href

    # Read GitBuilding's tab-separated BOM CSV
    with bom_csv_path.open(encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))

    def sort_key(row: dict[str, str]) -> tuple[int, str]:
        cat = (row.get("Category") or "").strip().lower()
        idx = CATEGORY_ORDER.index(cat) if cat in CATEGORY_ORDER else len(CATEGORY_ORDER)
        name = (row.get("Full Name") or row.get("Name in documentation") or "").strip().lower()
        return (idx, name)

    rows.sort(key=sort_key)

    table_rows = []
    for row in rows:
        doc_name = (row.get("Name in documentation") or "").strip()
        full_name = (row.get("Full Name") or doc_name).strip()
        display_name = doc_name or full_name
        cat_raw = (row.get("Category") or "").strip().lower()
        cat_label = CATEGORY_LABELS.get(cat_raw, cat_raw.title() or "Other")
        qty = (row.get("Qty") or "").strip()
        supplier = (row.get("Supplier 1") or "").strip()
        link = (row.get("Link") or "").strip()

        href = part_links.get(doc_name)
        if href:
            name_cell = f'<a href="{html.escape(href)}">{html.escape(display_name)}</a>'
        else:
            name_cell = html.escape(display_name)

        link_cell = (
            f'<a href="{html.escape(link)}" target="_blank" rel="noopener">Supplier</a>'
            if link
            else "—"
        )

        supplier_cell = html.escape(supplier) if supplier else "—"

        table_rows.append(
            "<tr>"
            f"<td>{name_cell}</td>"
            f"<td>{html.escape(cat_label)}</td>"
            f'<td class="bom-qty">{html.escape(qty)}</td>'
            f"<td>{supplier_cell}</td>"
            f"<td>{link_cell}</td>"
            "</tr>"
        )

    # While the starter example in electronics-software.md is still there, the
    # table is template content: highlight it like the TODO texts.
    electronics = Path("electronics-software.md")
    starter = electronics.is_file() and STARTER_TODO in electronics.read_text(encoding="utf-8")
    table_html = (
        (
            "\n<p><em>(TODO: These starter parts currently come from "
            '<a href="electronics-software.html">Electronics &amp; Haptic Cues</a>. '
            "Replace or expand them there — and add your 3D-printed parts and fasteners in "
            '<a href="3d-modelling-assembly.html">3D Modelling &amp; Printing</a> '
            "— to build your team's complete Bill of Materials.)</em></p>\n"
            if starter
            else ""
        )
        + '\n<div class="bom-table-wrap">\n'
        + ('<table class="bom-table bom-template">\n' if starter else '<table class="bom-table">\n')
        + "<thead><tr>"
        "<th>Component</th>"
        "<th>Category</th>"
        '<th class="bom-qty">Qty</th>'
        "<th>Supplier</th>"
        "<th>Link</th>"
        "</tr></thead>\n"
        "<tbody>\n"
        + "\n".join(table_rows)
        + "\n</tbody>\n</table>\n</div>\n"
    )

    pattern = re.compile(
        r'(<p>Download this as a <a href="index_BOM\.csv">CSV file</a></p>)([\s\S]*?)(<!-- GitBuilding Nav -->)',
        flags=re.IGNORECASE,
    )
    updated_html, count = pattern.subn(r"\1" + table_html + r"\3", bom_html, count=1)
    if count != 1:
        print("Warning: Could not locate BOM list block in index_BOM.html; leaving unchanged.")
        return

    bom_html_path.write_text(updated_html, encoding="utf-8")
    print(f"Rendered HTML BOM table with {len(rows)} rows into {bom_html_path}.")

    inject_image_lightbox(site_dir)
    inject_nav_groups(site_dir)
    set_page_headers(site_dir)


LIGHTBOX_SCRIPT = """
<script>
(function () {
  var overlay = document.createElement("div");
  overlay.className = "gb-lightbox";
  overlay.setAttribute("role", "dialog");
  overlay.setAttribute("aria-modal", "true");
  overlay.innerHTML =
    '<button type="button" class="gb-lightbox-close" aria-label="Close">&times;</button>' +
    '<img class="gb-lightbox-img" alt="" />' +
    '<div class="gb-lightbox-caption"></div>';
  document.body.appendChild(overlay);

  var lbImg = overlay.querySelector(".gb-lightbox-img");
  var lbCap = overlay.querySelector(".gb-lightbox-caption");
  var closeBtn = overlay.querySelector(".gb-lightbox-close");

  function closeLightbox() {
    overlay.classList.remove("open");
    document.body.style.overflow = "";
  }

  overlay.addEventListener("click", function (e) {
    if (e.target === overlay || e.target === closeBtn) closeLightbox();
  });
  document.addEventListener("keydown", function (e) {
    if (e.key === "Escape" && overlay.classList.contains("open")) closeLightbox();
  });

  document.querySelectorAll("img").forEach(function (img) {
    if (img.closest("nav, .nav-list, .gb-lightbox")) return;
    img.style.cursor = "zoom-in";
    if (!img.title) img.title = "Click to view fullscreen";
    img.addEventListener("click", function (e) {
      e.preventDefault();
      lbImg.src = img.currentSrc || img.src;
      lbImg.alt = img.alt || "";
      lbCap.textContent = img.alt || "";
      lbCap.style.display = img.alt ? "block" : "none";
      overlay.classList.add("open");
      document.body.style.overflow = "hidden";
    });
  });
})();
</script>
"""


def inject_image_lightbox(site_dir: Path) -> None:
    count = 0
    for html_path in site_dir.rglob("*.html"):
        if "haptic-cues-player" in html_path.parts:
            continue
        content = html_path.read_text(encoding="utf-8")
        if "gb-lightbox" in content or "</body>" not in content:
            continue
        updated = content.replace("</body>", LIGHTBOX_SCRIPT + "\n</body>", 1)
        html_path.write_text(updated, encoding="utf-8")
        count += 1
    print(f"Injected click-to-zoom image lightbox into {count} HTML pages.")


# Sidebar: "Course Guide" and "Project Deliverables" become buttons that show
# or hide their pages. Both start open; the browser remembers each choice.
NAV_GROUPS_SCRIPT = """
<script>
(function () {
  var list = document.querySelector(".nav-list");
  if (!list) return;
  var groups = [
    { id: "course-guide", title: "Course Guide", first: "index.html" },
    { id: "project-deliverables", title: "Project Deliverables", first: "concept-haptic-interaction.html" }
  ];
  var items = Array.prototype.slice.call(list.children);
  function startsGroup(li) {
    var a = li.querySelector(":scope > a");
    if (!a) return null;
    var href = a.getAttribute("href") || "";
    for (var g = 0; g < groups.length; g++) {
      if (href.slice(-groups[g].first.length) === groups[g].first) return groups[g];
    }
    return null;
  }
  var current = null, members = {};
  items.forEach(function (li) {
    var g = startsGroup(li);
    if (g) { current = g; members[g.id] = []; }
    if (current && li.id !== "nav-search" && !li.querySelector(".navhome")) members[current.id].push(li);
  });
  groups.forEach(function (g) {
    var lis = members[g.id];
    if (!lis || !lis.length) return;
    var key = "atihci-nav:" + g.id;
    var open = true;
    try { open = localStorage.getItem(key) !== "closed"; } catch (e) {}
    var head = document.createElement("li");
    head.className = "nav-group nav-group-" + g.id;
    var btn = document.createElement("button");
    btn.type = "button";
    btn.textContent = g.title;
    head.appendChild(btn);
    lis[0].parentNode.insertBefore(head, lis[0]);
    function apply() {
      btn.setAttribute("aria-expanded", String(open));
      lis.forEach(function (li) { li.hidden = !open; });
    }
    btn.addEventListener("click", function () {
      open = !open;
      try { localStorage.setItem(key, open ? "open" : "closed"); } catch (e) {}
      apply();
    });
    apply();
  });
  list.classList.add("js-nav-groups");

  // Phones: the menu icon opens and closes the menu with each tap
  // (GitBuilding opens it on hover only, which a touch screen cannot undo).
  var sidebar = document.querySelector("nav.sidebar");
  var icon = sidebar && sidebar.querySelector(".menu-icon");
  if (sidebar && icon) {
    sidebar.classList.add("js-menu");
    icon.setAttribute("role", "button");
    icon.setAttribute("aria-label", "Menu");
    icon.setAttribute("aria-expanded", "false");
    function setMenu(open) {
      sidebar.classList.toggle("menu-open", open);
      icon.setAttribute("aria-expanded", String(open));
    }
    icon.addEventListener("click", function (e) {
      e.preventDefault();
      setMenu(!sidebar.classList.contains("menu-open"));
    });
    document.addEventListener("click", function (e) {
      if (!sidebar.contains(e.target)) setMenu(false);
    });
    document.addEventListener("keydown", function (e) {
      if (e.key === "Escape") setMenu(false);
    });
  }
})();
</script>
"""


def inject_nav_groups(site_dir: Path) -> None:
    count = 0
    for html_path in site_dir.rglob("*.html"):
        if "haptic-cues-player" in html_path.parts:
            continue
        content = html_path.read_text(encoding="utf-8")
        if "atihci-nav:" in content or "</body>" not in content or "nav-list" not in content:
            continue
        updated = content.replace("</body>", NAV_GROUPS_SCRIPT + "\n</body>", 1)
        html_path.write_text(updated, encoding="utf-8")
        count += 1
    print(f"Injected collapsible sidebar groups into {count} HTML pages.")


# Page headers: the Project Deliverables pages show the project name (Title in
# buildconf.yaml); the Course Guide pages show the course name instead.
COURSE_NAME = "Advanced Topics in Human Computer Interaction"
COURSE_AUTHOR_HTML = '<a href="https://github.com/JuanOlaya" target="_blank" rel="noopener">Juan Olaya</a>, Lecturer'
PLACEHOLDERS = ("Project Name", "Student Team Name")
FIRST_DELIVERABLE = "concept-haptic-interaction.md"


def course_guide_pages() -> set[str]:
    """Pages listed in the Navigation of buildconf.yaml before the first deliverable."""
    conf = Path("buildconf.yaml")
    if not conf.is_file():
        return set()
    pages = set()
    for link in re.findall(r"^\s*Link:\s*(\S+)", conf.read_text(encoding="utf-8"), flags=re.MULTILINE):
        if link == FIRST_DELIVERABLE:
            break
        pages.add(re.sub(r"\.md$", ".html", link))
    return pages


def set_page_headers(site_dir: Path) -> None:
    guide = course_guide_pages()
    for html_path in site_dir.rglob("*.html"):
        if "haptic-cues-player" in html_path.parts:
            continue
        content = html_path.read_text(encoding="utf-8")
        title = re.search(r'<h1 class="site-title">(.*?)</h1>', content)
        if not title:
            continue
        project = title.group(1)
        rel = html_path.relative_to(site_dir).as_posix()
        if rel in guide:
            # Course Guide: course name & lecturer in the header, sidebar, tab and footer
            content = content.replace(f'<h1 class="site-title">{project}</h1>', f'<h1 class="site-title">{COURSE_NAME}</h1>', 1)
            content = content.replace(f"<title>{project}</title>", f"<title>{COURSE_NAME}</title>", 1)
            content = content.replace(f'<p class="license">{project} is released', f'<p class="license">{COURSE_NAME} is released', 1)
            content = content.replace(f'<p class="affiliation">{COURSE_NAME}, ', '<p class="affiliation">', 1)
            content = re.sub(
                r'(<p class="author">by )[^<]+(</p>)',
                rf'\1{COURSE_AUTHOR_HTML}\2',
                content,
                count=1,
            )
            content = re.sub(
                r'(<p class="author">©\d{4} )[^<]+(</p>)',
                rf'\1{COURSE_AUTHOR_HTML}\2',
                content,
                count=1,
            )
            content = re.sub(
                rf'(<a class="navhome" href="[^"]*">\s*){re.escape(project)}(\s*</a>)',
                lambda m: m.group(1) + COURSE_NAME + m.group(2),
                content,
                count=1,
            )
        else:
            # Project Deliverables: highlight the names still to replace
            for name in PLACEHOLDERS:
                content = re.sub(
                    rf'(<(?:h1 class="site-title"|p class="author"|p class="license")>(?:by |©\d{{4}} )?){re.escape(name)}\b',
                    rf'\1<span class="todo-field">{name}</span>',
                    content,
                )
        html_path.write_text(content, encoding="utf-8")
    print(f"Set page headers ({len(guide)} Course Guide pages show the course name).")


if __name__ == "__main__":
    main()
