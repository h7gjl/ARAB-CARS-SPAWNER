# حالة تنفيذ إضافة GoldHEN

## ما أضيف في هذه المرحلة
- نقطة دخول GoldHEN وفق قالب GoldHEN الرسمي: `plugin_load(int32_t argc, const char *argv[])`.
- نقطة خروج `plugin_unload` بالتوقيع نفسه.
- رموز `module_start` و`module_stop` كما في قالب GoldHEN.
- إشعار نظام عند تحميل الإضافة يوضح صراحة أنها نسخة تأسيسية.
- Makefile منفصل ينتج ملف PRX في `build/device/arab_cars_spawner.prx` عند توفر OpenOrbis وGoldHEN SDK.

## ما لم ينفذ
- لا توجد واجهة Overlay داخل GTA.
- لا توجد قراءة أزرار أو اختصار مثلث + مربع بعد.
- لا يوجد استدعاء مركبات.
- لا توجد أصول موديلات للمركبات الأربع.
- لا يوجد PKG مثبت أو مثبت تطبيق PS4.

## سبب التوقف قبل ادعاء الاكتمال
قالب GoldHEN يثبت دورة تحميل الإضافة فقط. لا يوفر وحده واجهة رسم داخل GTA أو دوال إنشاء مركبات. يجب عدم اختراع عناوين ذاكرة أو natives للعبة GTA V 1.57. لذلك هذا PRX، إن نجح بناؤه، هو اختبار تحميل حقيقي وليس مود منيو مكتمل.

## بناء PRX
من جذر المشروع بعد تثبيت OpenOrbis Toolchain وGoldHEN Plugins SDK:
```sh
export OO_PS4_TOOLCHAIN=/path/to/OpenOrbis-PS4-Toolchain
export GOLDHEN_SDK=/path/to/GoldHEN_Plugins_SDK
make device-prx
```
لا تنفذ إعداد تحميل الإضافة في `plugins.ini` قبل نجاح البناء واختبار تحميلها على جهاز تجريبي.
