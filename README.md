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
الـ PRX الحالي **اختبار إدخال فقط**. لا يرسم Overlay ولا يفتح قائمة داخل اللعبة ولا يستدعي مركبات. آخر بناء ناجح حجمه 4,046 بايت.

**لا يوجد PKG نهائي.** لا يوجد حتى الآن native invoker أو frame hook مثبت لنسخة CUSA00419 1.57، ولا ملفات المركبات المطلوبة، ولا تطبيق PS4/GP4. توجد الآن دراسة موثقة لمسار GNM hook من أمثلة GoldHEN الرسمية، لكنها ليست تنفيذ Overlay ولا تثبت توافق إصدار جهازك.

## آخر بناء آلي موثّق
- Commit: `371b570ecbbd7759cd8f7de15714bf033df6a3e0`
- [نتيجة بناء GoldHEN PRX](https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48701218209): نجح بتاريخ 2026-12-11.
- اسم الأثر: `arab-cars-spawner-prx-bootstrap`، الحجم: 4,046 بايت.
- SHA-256: `8fe332491e66b02751207b591a89f5774a5c16f47768d5ed555928a98d728af0`.
- هذا الأثر هو مراقب أزرار تجريبي فقط، وليس مود منيو ولا PKG تثبيت. لا تثبّته باعتباره النسخة النهائية.

## تقارير المشروع
- [INPUT_MONITOR_STATUS_AR.md](INPUT_MONITOR_STATUS_AR.md)
- [CUSA00419_PORT_AUDIT_AR.md](CUSA00419_PORT_AUDIT_AR.md)
- [DEVICE_STATUS_AR.md](DEVICE_STATUS_AR.md)
- [INSTALL_STATUS_AR.md](INSTALL_STATUS_AR.md)

## تدقيقات إضافية

- [VOID-LUA / Velora runtime research](VOID_LUA_RUNTIME_RESEARCH_AR.md)
- [Velora and GoldHEN compatibility gate](VELORA_COMPATIBILITY_GATE_AR.md)
- [Alternative RTM tool audit](ALTERNATIVE_RT_TOOL_AUDIT_AR.md)
- [Graphics hook research and CUSA00419 integration gates](GRAPHICS_HOOK_RESEARCH_AR.md)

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
