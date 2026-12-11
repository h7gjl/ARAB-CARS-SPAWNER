# حالة التثبيت — العربية

<badge>غير جاهز للتثبيت النهائي</badge>

## الموجود
- PRX تأسيسي يراقب Triangle + Square ويتأكد من اتصال اليد ثم يعرض إشعار نظام.
- آخر بناء PRX ناجح في CI: 4,046 بايت.
- نواة C++ تتضمن تنقل القائمة والبحث عن المركبات وتصنيفها.
- اختبارات النواة وEBOOT parser ناجحة.
- تصميم موثق لسلوك مثبت يحافظ على نسخة احتياطية من `plugins.ini`.

## سجلات البناء الأخيرة
- PRX:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699687804
- Core validation:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699681068
- EBOOT tests:
  https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48699681058

أثر PRX التمهيدي:
https://api.github.com/repos/h7gjl/ARAB-CARS-SPAWNER/actions/artifacts/16480513547/zip

## ما لا يزال غير موجود
- Overlay وقائمة داخل GTA.
- استدعاء مركبات فعلي متوافق مع CUSA00419 1.57.
- ملفات المركبات المطلوبة واعتمادياتها.
- تطبيق PS4 لتثبيت الإضافة وإزالتها.
- PARAM.SFO ومشروع GP4 متحقق منهما.
- ملف PKG نهائي.
- اختبار على جهاز PS4 فعلي.

## قرار التسليم
لا نُخرج PKG الآن؛ لأن الحزمة ستثبت إضافة لا تنفذ الوظيفة المطلوبة. هدفنا PKG واحد يثبت PRX وملفات بياناته ويضبط `plugins.ini` بأمان، لكن لا يبدأ بناء هذا المثبت قبل وجود PRX كامل وملفات موديلات قابلة للاستخدام.

لا تثبّت PRX التمهيدي باعتباره مود منيو.
