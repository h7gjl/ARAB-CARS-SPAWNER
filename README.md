# ARAB CARS SPAWNER — ULTIMATE EDITION

**Created by NOOR AL-DIN AHMAD AL-SALAYTA · 2026**

مشروع مصدر لإضافة GoldHEN تستهدف GTA V الأمريكية CUSA00419، إصدار 1.57، وطور القصة فقط.

## الموجود فعلياً
- كتالوج أسماء المركبات في `config/vehicles.json` (لا يتضمن ملفات موديلات).
- إعداد الاختصار المطلوب في `config/controls.json`.
- نموذج C++ أولي للكتالوج والقائمة، وليس واجهة داخل اللعبة.
- PRX يستخدم واجهات OpenOrbis الموثقة لتحميل خدمات المستخدم وقراءة حالة يد التحكم، ويراقب ضغط مثلث + مربع.
- تنظيف خيط المراقبة عند إلغاء تحميل الإضافة.
- سير عمل GitHub لبناء PRX والتحقق منه.

## الحالة الحالية
تنفيذ قراءة اليد هو **مرحلة اختبار إدخال فقط**. عند اكتشاف مثلث + مربع يعرض إشعار نظام. هذا لا يرسم Overlay ولا يفتح قائمة داخل اللعبة ولا يستدعي مركبات. بناء المصدر في GitHub Actions قيد التحقق؛ وحتى نجاح البناء لا يثبت عمله على جهاز PS4 فعلي.

**لا يوجد PKG نهائي.** تطبيق التثبيت وملف PARAM.SFO ومشروع GP4 لم تُنفذ، كما أن واجهة اللعبة وعمليات Spawn وموديلات المركبات غير منفذة.

راجع [INPUT_MONITOR_STATUS_AR.md](INPUT_MONITOR_STATUS_AR.md) و[DEVICE_STATUS_AR.md](DEVICE_STATUS_AR.md) و[INSTALL_STATUS_AR.md](INSTALL_STATUS_AR.md).

## البناء
اختبارات الكمبيوتر:
```sh
make host-test
```

بناء PRX:
```sh
export OO_PS4_TOOLCHAIN=/path/to/OpenOrbis-PS4-Toolchain
export GOLDHEN_SDK=/path/to/GoldHEN_Plugins_SDK
make device-prx
```

## مواصفات الاستهداف
- GTA V US: CUSA00419
- الإصدار المستهدف: 1.57
- PS4 Pro / GoldHEN
- واجهة مستقبلية: Cyber أسود وأزرق، Compact، عربية
- الاختصار المطلوب: مثلث + مربع
- Story Mode فقط

## تنبيه
لا تفعّل الإضافة على جهازك قبل اكتمال التحقق من البناء ومراجعة التوافق على PS4. لا تستخدمها في GTA Online.
