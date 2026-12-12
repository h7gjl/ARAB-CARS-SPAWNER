let vehicles = [];
const root = document.querySelector("#vehicles");
const count = document.querySelector("#count");
const search = document.querySelector("#search");
const STORAGE_KEY = "acs-favorites-v1";

function loadFavorites() {
  try {
    return new Set(JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]"));
  } catch {
    return new Set();
  }
}
const favorites = loadFavorites();
let category = "all";
let selected = null;

function saveFavorites() {
  try {
    localStorage.setItem(STORAGE_KEY, JSON.stringify([...favorites]));
  } catch {}
}

function showNotice(message) {
  const n = document.querySelector("#notice");
  if (!n) return;
  n.textContent = message;
  n.hidden = false;
  clearTimeout(showNotice.timer);
  showNotice.timer = setTimeout(() => { n.hidden = true; }, 2200);
}

function mapCatalogVehicle(vehicle) {
  const isPickup = vehicle.category === "Pickup";
  return {
    ...vehicle,
    name: vehicle.name_ar,
    brand: vehicle.manufacturer,
    type: isPickup ? "بيك أب" : "دفع رباعي",
    icon: isPickup ? "🛻" : "🚙"
  };
}

async function loadVehicles() {
  const response = await fetch("../config/vehicles.json", { cache: "no-store" });
  if (!response.ok) throw new Error("HTTP " + response.status);
  const catalog = await response.json();
  if (!catalog || !Array.isArray(catalog.vehicles)) {
    throw new Error("ملف الكتالوج لا يحتوي قائمة مركبات صحيحة");
  }
  return catalog.vehicles.map(mapCatalogVehicle);
}

function render() {
  const term = search.value.trim().toLowerCase();
  const rows = vehicles.filter(v =>
    (category === "all" ||
      v.category === category ||
      (category === "favorites" && favorites.has(v.id))) &&
    (!term || (v.name + " " + v.brand).toLowerCase().includes(term))
  );

  count.textContent = String(rows.length).padStart(2, "0");
  root.innerHTML = rows.length ? rows.map(v => `
    <article class="vehicle" data-id="${v.id}" tabindex="0">
      <div class="vehicle-top">
        <span>ACS / ${v.category}</span>
        <button class="star ${favorites.has(v.id) ? "on" : ""}" data-fav="${v.id}" aria-label="تبديل المفضلة">
          ${favorites.has(v.id) ? "★" : "☆"}
        </button>
      </div>
      <div class="vehicle-icon">${v.icon}</div>
      <h4>${v.name}</h4>
      <div class="vehicle-meta"><span>${v.brand}</span><span>${v.type}</span></div>
    </article>
  `).join("") : '<div class="empty">لا توجد مركبات مطابقة للبحث</div>';
}

function toggleFavorite(id) {
  favorites.has(id) ? favorites.delete(id) : favorites.add(id);
  saveFavorites();
  render();
  if (selected === id) updateFavoriteButton();
  showNotice(favorites.has(id) ? "أضيفت للمفضلة" : "أزيلت من المفضلة");
}

function updateFavoriteButton() {
  const button = document.querySelector("#favoriteDetail");
  if (!button) return;
  button.textContent = favorites.has(selected) ? "إزالة من المفضلة ★" : "إضافة للمفضلة ♡";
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
  document.querySelectorAll(".filter").forEach(item =>
    item.classList.toggle("active", item === button)
  );
  render();
});

search.addEventListener("input", render);

function openDetails(id) {
  const vehicle = vehicles.find(item => item.id === id);
  if (!vehicle) return;
  selected = id;
  document.querySelector("#detailName").textContent = vehicle.name;
  document.querySelector("#detailMeta").textContent = vehicle.brand + " · " + vehicle.type;

  const note = document.querySelector("#details .detail-note");
  if (note) {
    note.textContent = vehicle.base_model
      ? "المركبة الأساسية المحددة داخل اللعبة: " + vehicle.base_model + ". هذا ربط شكلي بالكتالوج وليس ملف موديل مخصصا."
      : "هذه بطاقة كتالوج فقط. لم يتم تحديد مركبة أساسية من داخل اللعبة، وملف الموديل غير مرفق ولا يوجد استدعاء داخل GTA.";
  }

  updateFavoriteButton();
  document.querySelector("#details").showModal();
}

document.querySelector("#close").addEventListener("click", () =>
  document.querySelector("#details").close()
);
document.querySelector("#favoriteDetail").addEventListener("click", () =>
  toggleFavorite(selected)
);
document.querySelector("#details").addEventListener("click", event => {
  if (event.target === event.currentTarget) event.currentTarget.close();
});

async function startCatalog() {
  try {
    vehicles = await loadVehicles();
    render();
  } catch (error) {
    count.textContent = "00";
    root.innerHTML = '<div class="empty">تعذر تحميل config/vehicles.json — ' +
      String(error.message || error) + '</div>';
    showNotice("تعذر تحميل كتالوج المركبات");
  }
}

startCatalog();

if ("serviceWorker" in navigator && location.protocol.startsWith("http")) {
  window.addEventListener("load", () => {
    navigator.serviceWorker.register("./sw.js")
      .catch(() => showNotice("تعذر تفعيل وضع العمل دون إنترنت"));
  });
}
