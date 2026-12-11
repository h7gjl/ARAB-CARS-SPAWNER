# حالة مراقبة أزرار اليد — ARAB CARS SPAWNER

## ما أُضيف إلى المصدر
- تحميل `libSceUserService.sprx` وقراءة المستخدم الأساسي عبر `sceUserServiceGetInitialUser`.
- تحميل `libScePad.sprx` وحل رموز `scePadInit` و`scePadOpen` و`scePadReadState` و`scePadClose`.
- مراقبة Triangle + Square معاً، وعدم اعتماد بيانات الأزرار إذا كانت اليد غير متصلة.
- إشعار نظام عند الانتقال من عدم الضغط إلى الضغط.
- خيط مستقل للمراقبة مع علم إيقاف ذري وانتظار الخيط عند `plugin_unload`.

## التحقق البرمجي
- نجح بناء PRX بحجم 4,036 بايت في:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48697460653
- نجحت اختبارات النواة المحمولة في:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48697460693
- تعديل التحقق من اتصال اليد أُضيف بعد ذلك، ويجري بناء commit الجديد في GitHub Actions.

## حدود هذه المرحلة
- الإشعار ليس Overlay داخل اللعبة.
- لا توجد قائمة رسومية ولا تنقل بين المركبات.
- لا توجد أي استدعاءات Spawn أو عناوين ذاكرة مثبتة لـ GTA V CUSA00419 1.57.
- لا توجد ملفات موديلات للمركبات المطلوبة.
- لا يوجد PKG أو مثبت.

**نجاح البناء لا يثبت عمل قراءة اليد على جهاز PS4 فعلي.** لا تثبّت هذا كأنه مود منيو نهائي.
