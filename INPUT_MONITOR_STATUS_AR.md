# حالة مراقبة أزرار اليد — ARAB CARS SPAWNER

## ما أُضيف إلى المصدر
- تحميل `libSceUserService.sprx` وقراءة المستخدم الأساسي عبر `sceUserServiceGetInitialUser`.
- تحميل `libScePad.sprx` وحل رموز `scePadInit` و`scePadOpen` و`scePadReadState` و`scePadClose`.
- مراقبة Triangle + Square معاً، وعدم اعتماد بيانات الأزرار إذا كانت اليد غير متصلة.
- إشعار نظام عند الانتقال من عدم الضغط إلى الضغط.
- خيط مستقل للمراقبة مع علم إيقاف ذري وانتظار الخيط عند `plugin_unload`.

## التحقق البرمجي
- بناء PRX ناجح في CI، الحجم 4,046 بايت:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699687804
- اختبارات النواة المحمولة ناجحة:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699681068
- اختبارات أداة EBOOT ناجحة:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699681058
- أثر PRX:
  https://api.github.com/repos/h7gjl/ARAB-CARS-SPAWNER/actions/artifacts/16480513547/zip

## حدود هذه المرحلة
- الإشعار ليس Overlay داخل اللعبة.
- لا توجد قائمة رسومية ولا تنقل داخل GTA حتى الآن؛ تنقل القائمة المنفذ حالياً جزء من نواة C++ فقط.
- لا توجد استدعاءات Spawn أو عناوين ذاكرة مثبتة لـ GTA V CUSA00419 1.57.
- لا توجد ملفات موديلات للمركبات المطلوبة.
- لا يوجد PKG أو مثبت.

**نجاح CI لا يثبت عمل قراءة اليد أو التوافق على جهاز PS4 فعلي.** لا تثبّت هذا كأنه مود منيو نهائي.
