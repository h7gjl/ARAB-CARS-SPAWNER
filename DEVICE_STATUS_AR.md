# حالة تنفيذ إضافة GoldHEN

## ما تم تنفيذه
- نقطة دخول GoldHEN: `plugin_load(int32_t argc, const char *argv[])`.
- نقطة خروج GoldHEN: `plugin_unload(int32_t argc, const char *argv[])`.
- رموز `module_start` و`module_stop` وفق قالب GoldHEN.
- إشعار عند تحميل الإضافة يوضح أنها نسخة تأسيسية.
- بناء PRX ناجح في GitHub Actions باستخدام OpenOrbis v0.5.4 وGoldHEN Plugin SDK.
- الناتج: `build/device/arab_cars_spawner.prx`، حجمه 2,726 بايت.

## ما لا يزال غير منفذ
- لا توجد واجهة Overlay داخل GTA.
- لا توجد قراءة لأزرار اليد ولا اختصار مثلث + مربع.
- لا يوجد استدعاء مركبات.
- لا توجد ملفات موديلات للمركبات الأربع.
- لا يوجد PKG مثبت أو مثبت تطبيق PS4.
- لم يجر اختبار تحميل على جهاز PS4 فعلي.

## تحذير
هذا PRX حقيقي من ناحية البناء والتغليف كإضافة GoldHEN، لكنه لا يحقق وظيفة المود منيو. لا تفعّل تحميله على جهازك على أنه إصدار نهائي.
