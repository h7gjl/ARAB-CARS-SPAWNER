# تدقيق محتوى المركبات في Expulsion V7.0

تاريخ المراجعة: 2026-12-11
الهدف: معرفة هل يمكن الاستفادة من Expulsion V7 لتوفير سيارات Arab Cars Spawner الأربع على GTA V US CUSA00419 1.57.

## الملفات التي فُحصت فعلياً
تمت قراءة ملفات منشورة ضمن مستودع أرشيف الحزمة:
- `PS4/data/Expulsion/LUA-Scripts/LushModzFunV1Menu.lua`
- `PS4/data/Expulsion/LUA-Scripts/README.txt`
- `INSTALL.txt`
- `docs/new-console-ready-files.json`

## نتيجة فحص قائمة LushModz Fun V1
قسم Vehicle Arcade يحتوي فقط على:
- Vehicle Hop: رفع المركبة الحالية.
- Forward Boost: دفع المركبة الحالية للأمام.
- Paint Roulette: تغيير لون المركبة الحالية.
- Pit Stop: إصلاح وتنظيف المركبة الحالية.
- Right Side Up: إعادة المركبة الحالية لوضعها الصحيح.

كل هذه الخيارات تستدعي `a.fun(id,power)` على المركبة الحالية. لا توجد صفحة اختيار موديل، ولا اسم موديل مركبة، ولا دالة Spawn في هذا السكربت.

قسم Animal Rides يستدعي `a.mount_start` لستة حيوانات: deer وcow وboar وpig وhusky وmountain_lion. هذه ليست مركبات سيارات ولا تحقق طلبنا.

## ماذا عن إعلان 104 مركبات معدلة؟
فيديو إطلاق Expulsion V7 يعلن 104 Modded Vehicles. لكن المواد التي أمكن فحصها لا تقدم قائمة أسماء قابلة للتحقق لهذه المركبات ولا تثبت وجود Land Cruiser 300 أو Nissan Patrol أو Hilux أو Mercedes G63 ضمنها.

ملف الحزمة المعلن في سجل الأرشيف حجمه 790,037 بايت، وقائمة الملفات المحددة في بيان الحزمة تركز على PRX وملفات Lua وAPI والتراخيص. لم نجد في هذه القائمة ملفات موديلات سيارات PS4 الأربع أو بياناً يربطها بأسماء موديلات محددة.

لذلك نسجل الإعلان كادعاء من الناشر، وليس كدليل على توافر سياراتنا الأربع.

## النتيجة الهندسية
- Expulsion V7 يمكن أن يكون مرجعاً لواجهة Lua ورسومها وقراءة أزرارها.
- سكربت LushModz Fun V1 لا يوفر مستدعي سيارات؛ خياراته تتعامل مع المركبة التي يقودها اللاعب.
- إعلان 104 مركبات لا يكفي لاختيار أو دمج أي موديل دون قائمة أسماء وفحص ملفات الأصول.
- لا نضيف زر Spawn وهمياً ولا نربط السيارات الأربع بأسماء موديلات GTA عشوائية.
- لا نعيد توزيع PRX أو بيانات الحزمة ضمن مشروعنا قبل استكمال مراجعة الترخيص والاعتماديات والتوافق.

## الخطوة التالية
نحتاج دليلاً قابلاً للفحص على واحد من المسارين:
1. قائمة موثقة داخل Expulsion V7 تحدد أسماء/معرّفات المركبات المعدلة، مع إثبات وجود السيارات الأربع المطلوبة بالضبط.
2. أصول PS4 منفصلة ومرخصة للسيارات الأربع مع مسار تحميل/تسجيل يدعمه runtime على CUSA00419.

حتى ذلك الحين، لا يوجد أساس فني صحيح لكتابة دالة Spawn خاصة بهذه السيارات.

## المصادر
- Expulsion V7 INSTALL: https://github.com/Speedy-away/whatsite/blob/86d5e810db6b7f9240cf434f17c76514bb70b77e/downloads/console-ready/expulsion-v7-ready/INSTALL.txt
- LushModzFunV1Menu.lua: https://github.com/Speedy-away/whatsite/blob/86d5e810db6b7f9240cf434f17c76514bb70b77e/downloads/console-ready/expulsion-v7-ready/PS4/data/Expulsion/LUA-Scripts/LushModzFunV1Menu.lua
- Lua scripts README: https://github.com/Speedy-away/whatsite/blob/86d5e810db6b7f9240cf434f17c76514bb70b77e/downloads/console-ready/expulsion-v7-ready/PS4/data/Expulsion/LUA-Scripts/README.txt
- Archive manifest: https://github.com/Speedy-away/whatsite/blob/86d5e810db6b7f9240cf434f17c76514bb70b77e/docs/new-console-ready-files.json
- Release video (104-vehicle claim): https://www.youtube.com/watch?v=sX8gF4V5klA

## الحالة
لم يتم تعديل أو تثبيت أي ملف على جهاز PS4. هذا التدقيق فحص ساكن لملفات المصدر والوثائق فقط.
