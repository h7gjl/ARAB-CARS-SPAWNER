# تدقيق مسار Velora 1.5 وVOID-LUA

تاريخ التدقيق: 2026-12-11
الهدف: GTA V US CUSA00419، تحديث 1.57، PS4، Story Mode.

## النتيجة الجديدة

ظهر مسار أقرب إلى طلب المشروع من Expulsion:
- Velora 1.5: ملف SPRX منفصل منشور على أنه مخصص لـ GTA V 1.57.
- VOID-LUA: مستودع عام يصف نفسه بأنه قائمة Lua لـ GTA V PS4 1.57 تعمل فوق Velora 1.5، ويذكر أداة استدعاء مركبات غير متزامنة.
- صفحة التنزيل تعرض SHA-256 لملف Velora.sprx: `e6e79ad27a87f2b7ea9d519167e5d9c48d096bdf1a17b2abf1de70c057bd2653`.
- وصف VOID يطلب تحديداً نسخة `beta Velora(4).sprx` التي بُني عليها جدول العناوين والبصمات، ويحذر من تشغيل السكربت على نسخة Velora مختلفة.
- وصف المصدر يذكر Lua 5.3، وGTA V 1.57، وEBOOT base `0x400000`، ومسار إعدادات ضمن `/data/Velora/lua/`.

## ما ثبت وما لم يثبت

| البند | النتيجة |
|---|---|
| وجود مشروع Lua يذكر 1.57 وvehicle spawner | مثبت من وصف المستودع وREADME المنشور |
| وجود تنزيل منفصل باسم Velora 1.5 وSHA-256 منشور | مثبت من صفحة التنزيل |
| CUSA00419 | صفحات تنزيل أخرى تذكر CUSA00419 لملف Velora، لكن لم نتحقق من ملف ثنائي فعلي أو اختبار جهاز |
| تطابق ملف التنزيل مع beta Velora(4).sprx | غير مثبت؛ بل توجد تسميات متعددة 1.4 و1.5 وbeta(4) |
| توافق Firmware 12.52 مع GoldHEN المذكور لدى المستخدم | غير مثبت |
| سلامة عناوين الذاكرة والـ native calls | لم تراجع الشيفرة كاملة؛ لم نثبتها |
| صلاحية ترخيص VOID لإعادة التوزيع أو الدمج | لا يوجد ترخيص ظاهر في وصف المستودع؛ لا ننسخ أو ندمج |
| تشغيل السيارات الأربع المطلوبة | غير مثبت؛ لا توجد ملفات موديلات مرخصة ومتحقق من صلاحيتها |

## نقطة حاسمة

وجود عبارة vehicle spawner لا يعني أن السكربت يدعم موديلات Land Cruiser 300 وPatrol وHilux وG63. يجب التفريق بين:
1. استدعاء مركبات أصلية موجودة داخل GTA.
2. إضافة موديلات خارجية تحتاج ملفات أصول وتحميل وstreaming متوافقاً مع PS4.

المصادر المتاحة لا تثبت أن VOID يحتوي ملفات الموديلات الأربع أو يتيح استيرادها.

## قرار المشروع

Velora/VOID هو الآن المسار الأول الذي يستحق تدقيقاً تقنياً إضافياً، لكنه ليس أساساً صالحاً لإنتاج PKG قبل مطابقة الملف الثنائي المطلوب مع بصمة النسخة، وفحص المصدر الفعلي، وحسم الترخيص، والتحقق من توافق بيئة الجهاز.

لم يتم تنزيل أو تثبيت أي ملف على جهاز المستخدم. لم يتم إنشاء PKG. لا يجوز تعطيل فحوص البصمة أو تجربة عناوين ذاكرة غير مطابقة؛ قد يؤدي ذلك إلى انهيار اللعبة أو الجهاز.

## المراجع

- VOID-LUA: https://github.com/OptiTronOffical/VOID-LUA
- README: https://github.com/OptiTronOffical/VOID-LUA/blob/main/README.md
- Velora 1.5 download listing: https://whatwhatboy.com/console/ps4/downloads.html
- Velora/VOID install notes: https://whatwhatboy.com/console/mods/ps4/gta5/install.html
- CUSA and GTA V menu catalog: https://whatwhatboy.com/console/mods/ps4/gta5/
- User demonstration of Velora 1.5 and vehicle spawning: https://www.youtube.com/watch?v=z8WHtCibuGc

