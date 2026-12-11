# ARAB CARS SPAWNER — ULTIMATE EDITION

**Created by NOOR AL-DIN AHMAD AL-SALAYTA · 2026**

مشروع مصدر لإضافة GoldHEN تستهدف GTA V الأمريكية CUSA00419، إصدار 1.57، وطور القصة فقط.

## الموجود فعلياً
- كتالوج أسماء المركبات في `config/vehicles.json` (لا يتضمن ملفات موديلات).
- إعداد الاختصار المطلوب في `config/controls.json`.
- نواة C++ للقائمة: تنقل بالأسهم مع الالتفاف وقراءة العنصر المحدد بأمان.
- نواة كتالوج المركبات: بحث بالمعرّف وتصنيف حسب الفئة.
- PRX يحمّل خدمات المستخدم وواجهة Pad ويرصد Triangle + Square بعد التحقق من اتصال اليد.
- إشعار نظام عند اكتشاف الاختصار، مع إيقاف منظم لخيط المراقبة.
- اختبارات نواة محمولة ناجحة وبناء PRX ناجح في GitHub Actions.

## الحالة الحالية
الـ PRX الحالي **نموذج تشخيصي فقط**: يتحقق من CUSA00419 وإصدار 01.57، ويركب GNM frame-submit hook يمرر الاستدعاء الأصلي دون تعديل أوامر الرسم، إضافة إلى مراقبة Triangle + Square. لا يرسم Overlay ولا يفتح قائمة داخل اللعبة ولا يستدعي مركبات. طابور الأوامر المضاف حالياً غير موصول بعد بمراقب اليد أو بخيط اللعبة. آخر بناء تشخيصي ناجح حجمه 9,347 بايت.

**لا يوجد PKG نهائي.** لا يوجد حتى الآن native invoker أو Overlay أو Spawn فعلي، ولم يتم التحقق من تشغيل GNM hook على جهاز PS4؛ الموجود حالياً hook تشخيصي جرى تجميعه آلياً فقط. كما لا توجد ملفات المركبات المطلوبة ولا تطبيق PS4/GP4 نهائي.

## آخر بناء آلي موثّق
- Commit تشخيص GNM: `0c9e8e6d5d825a1ae49fc58fc4adddd3ad317245`
- [نتيجة بناء PRX التشخيصي](https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48702335161): نجح بناء PRX ورفع الأثر.
- الأثر: `arab-cars-spawner-prx-bootstrap`، الحجم: 9,347 بايت.
- SHA-256: `84f1c014b2b433af089492335619a7334e70fdbeed0317a3db732946a666a901`.
- هذا ليس اختباراً على جهاز PS4، ولا يثبت أن الـ hook يعمل على اللعبة فعلياً؛ لا تثبّته باعتباره مود منيو نهائي.

- Commit: `371b570ecbbd7759cd8f7de15714bf033df6a3e0`
- [نتيجة بناء GoldHEN PRX](https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48701218209): نجح بتاريخ 2026-12-11.
- اسم الأثر: `arab-cars-spawner-prx-bootstrap`، الحجم: 4,046 بايت.
- SHA-256: `8fe332491e66b02751207b591a89f5774a5c16f47768d5ed555928a98d728af0`.
- هذا أثر سابق لمراقب أزرار فقط، وليس مود منيو ولا PKG تثبيت. الأثر الأحدث موثق أعلاه.

## تقارير المشروع
- [INPUT_MONITOR_STATUS_AR.md](INPUT_MONITOR_STATUS_AR.md)
- [CUSA00419_PORT_AUDIT_AR.md](CUSA00419_PORT_AUDIT_AR.md)
- [DEVICE_STATUS_AR.md](DEVICE_STATUS_AR.md)
- [INSTALL_STATUS_AR.md](INSTALL_STATUS_AR.md)

## تدقيقات إضافية

- [Runtime paths comparison and delivery gates](RUNTIME_PATHS_AND_DELIVERY_GATES_AR.md)
- [VOID-LUA / Velora runtime research](VOID_LUA_RUNTIME_RESEARCH_AR.md)
- [Velora and GoldHEN compatibility gate](VELORA_COMPATIBILITY_GATE_AR.md)
- [Alternative RTM tool audit](ALTERNATIVE_RT_TOOL_AUDIT_AR.md)
- [Graphics hook research and CUSA00419 integration gates](GRAPHICS_HOOK_RESEARCH_AR.md)
- [Script-thread reference audit and US port boundary](SCRIPT_THREAD_REFERENCE_AUDIT_AR.md)
- [Script-thread rendering architecture and US/EU target boundary](SCRIPT_THREAD_RENDERING_RESEARCH_AR.md)

## البناء
```sh
make host-test
```

```sh
export OO_PS4_TOOLCHAIN=/path/to/OpenOrbis-PS4-Toolchain
export GOLDHEN_SDK=/path/to/GoldHEN_Plugins_SDK
make device-prx
```

## مواصفات الاستهداف
- GTA V US: CUSA00419
- الإصدار: 1.57
- PS4 Pro / GoldHEN
- واجهة مستقبلية: Cyber أسود وأزرق، Compact، عربية
- الاختصار: مثلث + مربع
- Story Mode فقط

## تنبيه التوافق
ملاحظات إصدار GoldHEN v2.4b18 الرسمية تسرد دعماً حتى Firmware 11.00؛ Firmware 12.52 غير مذكور ضمن القائمة المنشورة. لذلك لا نعلن توافق إعداد 12.52 قبل التحقق الفعلي.

## تنبيه
لا تفعّل الإضافة على جهازك على أنها مود منيو نهائي. نجاح البناء لا يثبت التوافق أو التشغيل على PS4. لا تستخدمها في GTA Online.

- [Expulsion V7.0 reference audit for CUSA00419](EXPULSION_V7_REFERENCE_AUDIT_AR.md)
- [Velora 1.5 and VOID-LUA technical audit](VELORA_VOID_AUDIT_AR.md)
- [VOID vehicle spawner function audit](VOID_VEHICLE_SPAWNER_AUDIT_AR.md)

- [Exact requested vehicle asset policy](EXACT_VEHICLE_ASSET_POLICY_AR.md)
- [NeoGen PS4 vehicle conversion audit](NEOGEN_PS4_VEHICLE_CONVERSION_AUDIT_AR.md)
- [Firmware and game update compatibility gate](FIRMWARE_AND_GAME_UPDATE_COMPATIBILITY_GATE_AR.md)
