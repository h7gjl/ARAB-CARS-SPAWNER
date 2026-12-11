const vehicles=[
{id:"toyota_land_cruiser_300",name:"تويوتا لاندكروزر 300",brand:"Toyota",category:"SUV",type:"دفع رباعي",icon:"🚙"},
{id:"nissan_patrol",name:"نيسان باترول",brand:"Nissan",category:"SUV",type:"دفع رباعي",icon:"🚘"},
{id:"toyota_hilux",name:"تويوتا هايلكس",brand:"Toyota",category:"Pickup",type:"بيك أب",icon:"🛻"},
{id:"mercedes_g63",name:"مرسيدس G63",brand:"Mercedes-Benz",category:"SUV",type:"دفع رباعي",icon:"🚙"}
];
const root=document.querySelector("#vehicles"),count=document.querySelector("#count"),search=document.querySelector("#search");
const STORAGE_KEY="acs-favorites-v1";
function loadFavorites(){try{return new Set(JSON.parse(localStorage.getItem(STORAGE_KEY)||"[]"))}catch{return new Set()}}
const favorites=loadFavorites();let category="all",selected=null;
function saveFavorites(){try{localStorage.setItem(STORAGE_KEY,JSON.stringify([...favorites]))}catch{}}
function showNotice(message){const n=document.querySelector("#notice");if(!n)return;n.textContent=message;n.hidden=false;clearTimeout(showNotice.timer);showNotice.timer=setTimeout(()=>n.hidden=true,2200)}
function render(){
 const term=search.value.trim().toLowerCase();
 const rows=vehicles.filter(v=>(category==="all"||v.category===category||(category==="favorites"&&favorites.has(v.id)))&&(!term||(v.name+" "+v.brand).toLowerCase().includes(term)));
 count.textContent=String(rows.length).padStart(2,"0");
 root.innerHTML=rows.length?rows.map(v=>`<article class="vehicle" data-id="${v.id}" tabindex="0"><div class="vehicle-top"><span>ACS / ${v.category}</span><button class="star ${favorites.has(v.id)?"on":""}" data-fav="${v.id}" aria-label="تبديل المفضلة">${favorites.has(v.id)?"★":"☆"}</button></div><div class="vehicle-icon">${v.icon}</div><h4>${v.name}</h4><div class="vehicle-meta"><span>${v.brand}</span><span>${v.type}</span></div></article>`).join(""):'<div class="empty">لا توجد مركبات مطابقة للبحث</div>';
}
function toggleFavorite(id){favorites.has(id)?favorites.delete(id):favorites.add(id);saveFavorites();render();if(selected===id)updateFavoriteButton();showNotice(favorites.has(id)?"أضيفت للمفضلة":"أزيلت من المفضلة")}
function updateFavoriteButton(){const b=document.querySelector("#favoriteDetail");b.textContent=favorites.has(selected)?"إزالة من المفضلة ★":"إضافة للمفضلة ♡"}
root.addEventListener("click",e=>{const fav=e.target.closest("[data-fav]");if(fav){e.stopPropagation();toggleFavorite(fav.dataset.fav);return}const card=e.target.closest("[data-id]");if(card)openDetails(card.dataset.id)});
root.addEventListener("keydown",e=>{if((e.key==="Enter"||e.key===" ")&&e.target.matches("[data-id]")){e.preventDefault();openDetails(e.target.dataset.id)}});
document.querySelector("#filters").addEventListener("click",e=>{const b=e.target.closest("[data-category]");if(!b)return;category=b.dataset.category;document.querySelectorAll(".filter").forEach(x=>x.classList.toggle("active",x===b));render()});
search.addEventListener("input",render);
function openDetails(id){const v=vehicles.find(x=>x.id===id);if(!v)return;selected=id;document.querySelector("#detailName").textContent=v.name;document.querySelector("#detailMeta").textContent=v.brand+" · "+v.type;updateFavoriteButton();document.querySelector("#details").showModal()}
document.querySelector("#close").addEventListener("click",()=>document.querySelector("#details").close());
document.querySelector("#favoriteDetail").addEventListener("click",()=>toggleFavorite(selected));
document.querySelector("#details").addEventListener("click",e=>{if(e.target===e.currentTarget)e.currentTarget.close()});
render();
if("serviceWorker" in navigator && location.protocol.startsWith("http")){window.addEventListener("load",()=>navigator.serviceWorker.register("./sw.js").catch(()=>showNotice("تعذر تفعيل وضع العمل دون إنترنت")))}
