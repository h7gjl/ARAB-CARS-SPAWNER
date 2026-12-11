# حالة تنفيذ إضافة GoldHEN

## ما تم تنفيذه
- نقاط دخول وخروج GoldHEN: `plugin_load` و`plugin_unload` مع `module_start` و`module_stop`.
- PRX يحمّل خدمات المستخدم وواجهة Pad ديناميكياً.
- خيط مراقبة يقرأ حالة يد التحكم ويتحقق من اتصالها، ثم يرصد ضغط Triangle + Square معاً.
- إشعار نظام عند اكتشاف الاختصار.
- إيقاف ذري لخيط المراقبة وانتظار انتهائه عند إلغاء تحميل الإضافة.
- نجاح بناء PRX عبر OpenOrbis v0.5.4 وGoldHEN Plugin SDK.
- الناتج الأخير: `build/device/arab_cars_spawner.prx`، الحجم 4,046 بايت.
- نجاح اختبارات النواة المحمولة.

سجل بناء PRX:
https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48698102055

أثر البناء:
https://api.github.com/repos/h7gjl/ARAB-CARS-SPAWNER/actions/artifacts/16479653259/zip

## حدود التنفيذ الحالي
- اكتشاف الأزرار يرسل إشعار نظام فقط؛ لا يفتح Overlay.
- لا توجد قائمة مرئية داخل GTA أو تنقل بين الخيارات.
- لا يوجد native invoker أو frame hook مثبتان لنسخة CUSA00419 1.57.
- لا يوجد Spawn فعلي للمركبات.
- لا توجد ملفات موديلات Land Cruiser 300 أو Patrol أو Hilux أو G63.
- لا يوجد مثبت PS4 أو PKG نهائي.
- لم يتم اختبار PRX على PS4 Pro فعلي.

## تحذير
هذا PRX اختبار إدخال، وليس مود منيو. نجاح البناء لا يثبت تحميله أو عمله على الجهاز. لا تفعّل هذه النسخة على أنها إصدار نهائي.
