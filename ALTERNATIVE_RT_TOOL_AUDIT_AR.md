# تدقيق مشروع Arise RTM كمرجع بديل

تاريخ الفحص: 2026-12-11

المستودع:
https://github.com/Amethxst/Arise-RTM-GTAV-PS4

## النتيجة المختصرة

المشروع مفتوح المصدر بترخيص MIT، ويستهدف GTA V 1.57 على PS4، ويذكر CUSA00419 الأمريكي وCUSA00411 الأوروبي. لكنه ليس مود منيو داخل اللعبة ولا إضافة PRX للتركيب على جهاز المستخدم؛ هو برنامج Windows خارجي يتصل بالـ PS4 عبر الشبكة وps4debug.

## عدم التوافق مع مشروعنا

README يحدد المتطلبات التالية:
- PS4 firmware 14.00 أو 14.02 مع GoldHEN.
- GTA V 1.57.
- كمبيوتر Windows على نفس الشبكة.
- .NET Framework 4.8.1.

كما أن الاختبار المعلن كان على firmware 14.00 و14.02 ونسخة GTA V الأوروبية CUSA00411. المستخدم المستهدف في مشروع Arab Cars Spawner يعمل على firmware 12.52 ويريد إضافة محلية تعمل من داخل GTA Story Mode دون الاعتماد على كمبيوتر Windows.

## الوظائف التي يقدمها فعلياً

- محرر ملابس وأزياء.
- تفعيل Fast Run.
- تعديل K/D وإحصائيات.
- أدوات Debug لقراءة وكتابة Stats.
- نقل اللاعب إلى متجر الملابس.

لا يظهر في README أنه يوفر واجهة Overlay داخل اللعبة أو Vehicle Spawn أو أصول سيارات Land Cruiser 300 / Patrol / Hilux / G63.

## قرار الدمج

**لا ندمج هذا المشروع في Arab Cars Spawner.**

أسباب القرار:
1. اختلاف نموذج التشغيل: تطبيق Windows خارجي وليس GoldHEN PRX داخل اللعبة.
2. اختلاف المتطلبات: Firmware 14.00/14.02 مقابل بيئة المستخدم 12.52.
3. تركيزه على GTA Online وإحصائيات الشخصيات، بينما مشروعنا Story Mode محلي.
4. لا يقدم وظيفة Spawn المطلوبة.

يمكن الاستفادة منه كمرجع تعليمي محدود لفهم تنظيم اتصال ps4debug، لكن لا ننقل منه عناوين ذاكرة أو عمليات كتابة Stats إلى مشروعنا.

## المصادر

- README: https://github.com/Amethxst/Arise-RTM-GTAV-PS4
- GameProfile.cs: https://github.com/Amethxst/Arise-RTM-GTAV-PS4/blob/main/GameProfile.cs
- PS4Connection.cs: https://github.com/Amethxst/Arise-RTM-GTAV-PS4/blob/main/PS4Connection.cs

## أثره على حالة المشروع

هذا التدقيق يستبعد مساراً يبدو لأول وهلة مناسباً بسبب ذكر GTA V 1.57 وCUSA00419، لكنه غير مناسب لهدفنا. لا يغير هذا التدقيق حقيقة أن PRX الحالي يراقب تركيبة الأزرار فقط، وأن Overlay وSpawn وPKG النهائي لم تُنفذ بعد.
