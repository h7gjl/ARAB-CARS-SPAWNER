# ARAB CARS SPAWNER — ULTIMATE EDITION

**Created by NOOR AL-DIN AHMAD AL-SALAYTA · 2026**

مشروع مصدر لإضافة GoldHEN تستهدف GTA V الأمريكية CUSA00419، إصدار 1.57، وطور القصة فقط.

## الموجود فعلياً
- كتالوج أسماء المركبات في `config/vehicles.json` (لا يتضمن ملفات موديلات).
- إعداد الاختصار المطلوب في `config/controls.json` (تعريف فقط، ليس إدخالاً فعالاً).
- نموذج C++ أولي للكتالوج والقائمة.
- نقطة دخول وخروج PRX وفق قالب GoldHEN الرسمي في `plugin_src/arab_cars_spawner/source/main.c`.
- Makefile لبناء PRX عند توفر OpenOrbis وGoldHEN Plugin SDK.
- سير عمل GitHub لبناء PRX تجريبياً.

## الحالة الحالية
الـ PRX الموجود في المصدر هو **نسخة تأسيسية لاختبار تحميل GoldHEN فقط**. عند تحميله يعرض إشعاراً يوضح أن Overlay واستدعاء المركبات غير منفذين. لم نثبت بعد أن ملف PRX بُني أو حُمّل على جهاز PS4.

لا يوجد PKG نهائي. هدف `make pkg` يتوقف عمداً لأن تطبيق التثبيت وملف PARAM.SFO ومشروع GP4 لم تُنفذ.

راجع [DEVICE_STATUS_AR.md](DEVICE_STATUS_AR.md) و[INSTALL_STATUS_AR.md](INSTALL_STATUS_AR.md).

## البناء
اختبارات الكمبيوتر:
```sh
make host-test
```

بناء PRX (بعد تثبيت المتطلبات):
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

## تنبيه
هذا المشروع لا يوفر حالياً Spawn أو Overlay أو قراءة أزرار داخل اللعبة. لا تفعّل سطر الإضافة في plugins.ini قبل الحصول على PRX مبني والتحقق منه. لا تستخدمه في GTA Online.
