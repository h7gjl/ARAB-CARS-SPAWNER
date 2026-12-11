const root = document.querySelector("#vehicles");
const count = document.querySelector("#count");
const search = document.querySelector("#search");
const STORAGE_KEY = "acs-favorites-v1";

let vehicles = [];
let favorites = loadFavorites();
let category = "all";
let selected = null;

function loadFavorites() {
  try {
    const value = JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]");
    return new Set(Array.isArray(value) ? value.filter(x => typeof x === "string") : []);
  } catch {
    return new Set();
  }
}

function saveFavorites() {
  try {
    localStorage.setItem(STORAGE_KEY, JSON.stringify([...favorites]));
  } catch {
    showNotice("تعذر حفظ المفضلة على هذا الجهاز");
  }
}

function showNotice(message) {
  const notice = document.querySelector("#notice");
  if (!notice) return;
  notice.textContent = message;
  notice.hidden = false;
  clearTimeout(showNotice.timer);
  showNotice.timer = setTimeout(() => { notice.hidden = true; }, 2200);
}

function normalizeVehicle(vehicle) {
  const icons = { SUV: "🚙", Pickup: "🛻", Sedan: "🚘", Sport: "🏎️" };
  const categoryNames = { SUV: "دفع رباعي", Pickup: "بيك أب", Sedan: "سيدان", Sport: "رياضية" };
  return {
    id: vehicle.id,
    name: vehicle.name_ar,
    brand: vehicle.manufacturer,
    category: vehicle.category,
    type: categoryNames[vehicle.category] || vehicle.category,
    icon: icons[vehicle.category] || "🚗",
    assetStatus: vehicle.asset_status
  };
}

async function loadCatalog() {
  try {
    const response = await fetch("../config/vehicles.json", { cache: "no-store" });
    if (!response.ok) throw new Error("catalog request failed");
    const data = await response.json();
    if (data.catalog_version !== 1 || !Array.isArray(data.vehicles)) {
      throw new Error("unsupported catalog schema");
    }
    vehicles = data.vehicles.map(normalizeVehicle);
    render();
  } catch (error) {
    console.error("Catalog load failed:", error);
    root.innerHTML = '<div class="empty">تعذر تحميل كتالوج المركبات. افتح الواجهة عبر خادم محلي أو GitHub Pages.</div>';
    count.textContent = "00";
    showNotice("الواجهة لم تستطع قراءة ملف بيانات المركبات");
  }
}

function render() {
  const term = search.value.trim().toLocaleLowerCase();
  const rows = vehicles.filter(vehicle => {
    const categoryMatch =
      category === "all" ||
      (category === "favorites" && favorites.has(vehicle.id)) ||
      vehicle.category === category;
    const text = (vehicle.name + " " + vehicle.brand).toLocaleLowerCase();
    return categoryMatch && (!term || text.includes(term));
  });

  count.textContent = String(rows.length).padStart(2, "0");
  root.innerHTML = rows.length
    ? rows.map(vehicle => {
        const isFavorite = favorites.has(vehicle.id);
        const safeId = escapeHtml(vehicle.id);
        return `<article class="vehicle" data-id="${safeId}" tabindex="0" role="button" aria-label="تفاصيل ${escapeHtml(vehicle.name)}">
          <div class="vehicle-top">
            <span>ACS / ${escapeHtml(vehicle.category)}</span>
            <button class="star ${isFavorite ? "on" : ""}" data-fav="${safeId}" aria-label="تبديل المفضلة">${isFavorite ? "★" : "☆"}</button>
          </div>
          <div class="vehicle-icon" aria-hidden="true">${vehicle.icon}</div>
          <h4>${escapeHtml(vehicle.name)}</h4>
          <div class="vehicle-meta"><span>${escapeHtml(vehicle.brand)}</span><span>${escapeHtml(vehicle.type)}</span></div>
        </article>`;
      }).join("")
    : '<div class="empty">لا توجد مركبات مطابقة للبحث</div>';
}

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, char => ({
    "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
  })[char]);
}

function toggleFavorite(id) {
  if (favorites.has(id)) favorites.delete(id);
  else favorites.add(id);
  saveFavorites();
  render();
  if (selected === id) updateFavoriteButton();
  showNotice(favorites.has(id) ? "أضيفت للمفضلة" : "أزيلت من المفضلة");
}

function updateFavoriteButton() {
  const button = document.querySelector("#favoriteDetail");
  if (!selected || !button) return;
  button.textContent = favorites.has(selected) ? "إزالة من المفضلة ★" : "إضافة للمفضلة ♡";
}

function openDetails(id) {
  const vehicle = vehicles.find(item => item.id === id);
  if (!vehicle) return;
  selected = id;
  document.querySelector("#detailName").textContent = vehicle.name;
  document.querySelector("#detailMeta").textContent = vehicle.brand + " · " + vehicle.type;
  const assetStatus = document.querySelector("#detailAssetStatus");
  assetStatus.textContent = vehicle.assetStatus === "verified"
    ? "ملف المركبة متحقق منه"
    : "ملف المركبة غير مرفق — العرض في الكتالوج فقط";
  assetStatus.dataset.available = vehicle.assetStatus === "verified" ? "true" : "false";
  document.querySelector("#details").showModal();
  updateFavoriteButton();
}

root.addEventListener("click", event => {
  const favorite = event.target.closest("[data-fav]");
  if (favorite) {
    event.stopPropagation();
    toggleFavorite(favorite.dataset.fav);
    return;
  }
  const card = event.target.closest("[data-id]");
  if (card) openDetails(card.dataset.id);
});

root.addEventListener("keydown", event => {
  if ((event.key === "Enter" || event.key === " ") && event.target.matches("[data-id]")) {
    event.preventDefault();
    openDetails(event.target.dataset.id);
  }
});

document.querySelector("#filters").addEventListener("click", event => {
  const button = event.target.closest("[data-category]");
  if (!button) return;
  category = button.dataset.category;
  document.querySelectorAll(".filter").forEach(item => {
    item.classList.toggle("active", item === button);
  });
  render();
});

search.addEventListener("input", render);
document.querySelector("#close").addEventListener("click", () => {
  document.querySelector("#details").close();
});
document.querySelector("#favoriteDetail").addEventListener("click", () => {
  if (selected) toggleFavorite(selected);
});
document.querySelector("#details").addEventListener("click", event => {
  if (event.target === event.currentTarget) event.currentTarget.close();
});

loadCatalog();
if ("serviceWorker" in navigator && location.protocol.startsWith("http")) {
  window.addEventListener("load", () => {
    navigator.serviceWorker.register("./sw.js").catch(() => {
      showNotice("تعذر تفعيل وضع العمل دون إنترنت");
    });
  });
}
