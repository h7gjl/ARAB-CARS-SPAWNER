# حالة التنفيذ الفعلية

آخر تحديث: 2026-12-11

## ما هو موجود في المستودع
- كتالوج C++ أولي وملف JSON لأسماء السيارات الأربع المطلوبة.
- إعداد اختصار مثلث + مربع.
- نموذج واجهة ويب للمعاينة فقط، وليس Overlay داخل PS4.
- اختبارات آلية للنواة المحمولة.
- PRX تشخيصي لمراقبة اليد والاختصار، مع بوابة عنوان اللعبة/الإصدار في البناء التشخيصي.

## ما تم بناؤه والتحقق منه آلياً
- نجحت اختبارات النواة المحمولة في GitHub Actions.
- تم بناء PRX تشخيصي باستخدام OpenOrbis وGoldHEN SDK.
- أحدث أثر PRX تشخيصي موثق: الحجم 9,347 بايت، commit `0c9e8e6d5d825a1ae49fc58fc4adddd3ad317245`.
- SHA-256 للأثر: `84f1c014b2b433af089492335619a7334e70fdbeed0317a3db732946a666a901`.

رابط البناء:
https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48702335161

**تنبيه:** هذا PRX تشخيصي وليس Overlay أو مود منيو. لا يوجد دليل أنه اختُبر على جهاز PS4 فعلياً، ولا ينبغي تثبيته باعتباره الإصدار المطلوب.

## ما أكده المستخدم عن بيئة التشغيل
أفاد المستخدم أن GTA V تفتح وتدخل Story Mode على جهازه مع Firmware 12.52. هذا يؤكد قابلية تشغيل نسخته الحالية بحسب تجربته، لكنه لا يكشف بصمة EBOOT ولا يحدد إن كانت نسخة 1.57 معدلة أو Backported. لذلك لا نعتمد عناوين ذاكرة أو Hooks بناءً على رقم الإصدار الظاهر فقط.

## نتيجة التدقيق الجديدة لمسار الواجهة
فحصنا دليل Expulsion V7 Lua API نفسه:
- Lua 5.4.8 مدمج، والسكربتات تُفعّل يدوياً من قائمة Expulsion.
- callback باسم `tick` يعمل على خيط menu-hook في كل game tick.
- API يتيح رسم نصوص ومستطيلات وأيقونات وقراءة أزرار Triangle وSquare.
- يمكن بناء واجهة Lua تجريبية ومراقبة اختصار مستقل مثلث + مربع من حيث الإمكانية البرمجية.
- لكنه لا يتيح arbitrary native invocation أو entity pointers.
- وظائف المركبات محدودة لإجراءات محلية مثل الإصلاح/التنظيف/تغيير الطلاء، وركوب حيوانات محددة؛ لا توجد وظيفة موثقة لإنشاء مركبة أو تحميل موديل سيارة مخصص.
- لذلك Expulsion مرجع لطبقة الواجهة فقط، وليس محرك Spawn. لم نثبت تشغيله على جهاز المستخدم أو توافقه مع FW 12.52.

التقرير التفصيلي:
https://github.com/h7gjl/ARAB-CARS-SPAWNER/blob/ps4-source-audit-and-host-tests/EXPULSION_V7_REFERENCE_AUDIT_AR.md

تدقيق VOID:
https://github.com/h7gjl/ARAB-CARS-SPAWNER/blob/ps4-source-audit-and-host-tests/VOID_VEHICLE_SPAWNER_AUDIT_AR.md

## ما اكتشفناه في البحث عن مسارات جاهزة
- توجد قوائم PS4 منشورة تدّعي دعم GTA V 1.57 وCUSA00419، مثل Crystalis وExpulsion وCyprus؛ وجود الحزمة لا يثبت وجود مستدعي سيارات مخصصة أو دعم موديلاتنا الأربع: https://ikaam.fr/ModMenu
- دليل تحويل السيارات الأكثر تفصيلاً الذي عثرنا عليه يحدد هدف PS4 باسم CUSA00411 01.57 فقط، ويتطلب قوالب من ملفات اللعبة نفسها. لا يجوز استخدامه كأنه يدعم CUSA00419: https://github.com/RaringM/ps5-gtav-menu/blob/main/docs/pack-author-guide.md
- VOID-LUA يصف مسار Spawn غير متزامن داخل runtime محدد (Velora Lua 5.3)، ويتحقق من صلاحية model name ثم يطلب تحميله وينشئ المركبة. لكنه مرتبط ببصمة beta Velora(4) وعناوين ذاكرة محددة؛ لا يوجد ترخيص واضح في README، ولم نتمكن من جلب ملف Lua نفسه لمراجعة الشيفرة. بصمة Velora 1.5 المستقلة المنشورة لا تثبت أنها نسخة beta(4) المطلوبة. كما أن هذا المسار لا يثبت توفر موديلات السيارات الأربع أو تحميل أصول Add-on خارجية.

## ما لم ينفذ
- Overlay عربي حقيقي داخل GTA.
- ربط واجهة Lua بـ runtime مثبت على جهاز المستخدم.
- اعتماد runtime Spawn مرخص ومحدد البصمة؛ VOID مرجع بحثي فقط حالياً.
- native invoker / game-thread bridge موثق ومختبر على CUSA00419 الفعلي.
- Spawn حقيقي متصل بالقائمة.
- ملفات PS4 للسيارات: Land Cruiser 300 وPatrol وHilux وG63.
- تحويل واختبار الأصول على CUSA00419 1.57.
- تطبيق تثبيت PS4 وPARAM.SFO وGP4 وPKG.
- اختبار كامل على PS4 Pro.

## ترتيب التنفيذ الصحيح
1. حسم بصمة EBOOT الفعلية لنسخة المستخدم قبل تثبيت أي Hook أو native profile.
2. اعتماد runtime مرخص وقابل للتحقق وتثبت ملاءمته لـ CUSA00419 وجهاز المستخدم.
3. بناء Overlay وربط الاختصار به، ثم اختبار فتحه وإغلاقه في Story Mode.
4. إثبات Spawn حقيقي لموديل صالح قبل إدخال أصول السيارات الأربع.
5. تجهيز ملفات السيارات الأربع بصيغة PS4 والتحقق منها على CUSA00419 1.57، دون بدائل.
6. بناء المثبت وPKG بعد اكتمال المكونات، ثم اختبار التثبيت والتشغيل على الجهاز.

## شرط التسليم النهائي
لا نعلن أن المشروع جاهز ولا نسلّم PKG نهائياً إلا بعد بناء الحزمة فعلياً، والتحقق من محتوياتها، وتجربة التثبيت وفتح القائمة واستدعاء السيارات الأربع في Story Mode. نجاح اختبارات الكمبيوتر أو بناء PRX تشخيصي لا يحقق هذه الشروط.


## تدقيق جديد لمحتوى المركبات في Expulsion V7

تم فحص سكربت `LushModzFunV1Menu.lua` المرفق فعلياً. قائمة Vehicle Arcade لا تستدعي مركبات جديدة؛ وظائفها تتعامل مع المركبة الحالية فقط: القفز والدفع وتغيير الطلاء والإصلاح/التنظيف وإعادة المركبة لوضعها الصحيح. قسم الحيوانات يستدعي حيوانات محددة ولا يحقق طلب السيارات.

إعلان ناشر Expulsion عن 104 مركبات معدلة لا يتضمن في الملفات التي فحصناها قائمة أسماء تثبت وجود Land Cruiser 300 أو Patrol أو Hilux أو G63. لذلك لم نعتمد الإعلان كدليل على أصول السيارات المطلوبة.

التقرير:
https://github.com/h7gjl/ARAB-CARS-SPAWNER/blob/ps4-source-audit-and-host-tests/EXPULSION_V7_VEHICLE_CONTENT_AUDIT_AR.md


## نتائج البناء والتحقق — 11 ديسمبر 2026

تم إصلاح أداة `tools/validate_vehicle_catalog.py` لتتوافق مع مخطط الكتالوج الفعلي، بما في ذلك حالة `required_custom_ps4_asset` وحقول متطلبات CUSA00419 وسياسة منع البدائل. أضيفت اختبارات تغطي هذه الحالات.

نتائج GitHub Actions على commit `b2da68687388683721de46ed167b601bb087946f`:
- Core validation: SUCCESS؛ فحص المخطط، بناء واختبارات النواة المحمولة، والتحقق من أن هدف PKG يرفض إخراجاً وهمياً.
- EBOOT identity tool tests: SUCCESS.

نتيجة بناء PRX على commit `830d210072311343ce3a0219ce29e5e8351bb1c5`:
- GoldHEN PRX build: SUCCESS.
- تم إنتاج artifact باسم `arab-cars-spawner-prx-bootstrap` بحجم 9,369 بايت.

**تنبيه جوهري:** هذا PRX هو bootstrap تشخيصي فقط. الكود الحالي يراقب Triangle + Square ويعرض إشعارات، ويتحقق من عنوان اللعبة وإصدارها، ويثبت GNM diagnostic hook لا يرسم Overlay ولا ينشئ مركبات. نجاح تجميع PRX لا يحوله إلى مود منيو وظيفي.

هدف `make pkg` ما زال محجوباً عمداً؛ لا يوجد مثبت PS4 مكتمل أو PARAM.SFO/GP4 صالح، كما لا توجد أصول PS4 للسيارات الأربع ولا backend Spawn. لم يتم إنتاج PKG ولم يتم اختبار أي ملف على جهاز المستخدم.

روابط نتائج البناء:
- Core validation: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48711414065
- EBOOT tests: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48711414211
- PRX build: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48711406497


## تحديث إضافي — 11 ديسمبر 2026

تمت إضافة طبقتين محمولتين مستقلتين عن واجهة PS4:
- `MenuController`: يعالج فتح القائمة وإغلاقها والتنقل والتأكيد والرجوع اعتماداً على أوامر التحكم.
- `MenuViewSnapshot`: ينتج لقطة عرض compact تحتوي العنوان والعناصر المرئية والعنصر المحدد ومؤشر بداية النافذة، لتستخدمها لاحقاً طبقة رسم فعلية.
- أضيفت اختبارات منفصلة للحالتين، وربطت ملفات المصدر والاختبارات في CMake.

التحقق الآلي:
- تشغيل Core validation رقم 191 اكتمل بنجاح بعد إضافة متحكم القائمة واختباراته.
- تشغيل Core validation رقم 198 اكتمل بنجاح بعد إضافة نموذج العرض واختباراته. كما اكتملت اختبارات أدوات EBOOT رقم 186 بنجاح على commit إضافة نموذج العرض.
- اختبارات أدوات EBOOT على commit متحكم القائمة اكتملت بنجاح.

**حدود ما أُنجز:** هذه طبقات منطقية قابلة للاختبار على الكمبيوتر. لا توجد حتى الآن طبقة رسم GNM/PS4 متصلة بها، ولا Backend Spawn، ولا موديلات PS4 للسيارات. لذلك لم يتغير وضع PKG النهائي: ما زال محجوباً ولا يوجد ملف تثبيت نهائي.


## تنفيذ طبقة إدخال القائمة — 11 ديسمبر 2026

تمت إضافة طبقة إدخال محمولة وربطها بطابور الأوامر الموجود دون تغيير PRX:

- `include/arabcars/input/menu_command.h`: تعريف أوامر القائمة الدلالية.
- `include/arabcars/input/menu_sink.h`: واجهة استقبال أحداث التحكم.
- `include/arabcars/input/menu_input_mapper.h`: تحويل أقنعة أزرار اليد إلى فتح/إغلاق/تنقل/اختيار/رجوع، مع منع تكرار الضغط وإعادة التنقل عند استمرار الضغط.
- `include/menu_input_command_sink.h` و`src/menu_input_command_sink.cpp`: محوّل يرسل الأحداث إلى `GameCommandQueue<64>` الموجود.
- `tests/menu_input_mapper_tests.cpp`: اختبارات للتركيبة Triangle + Square، ومدة الضغط، والتنقل والتكرار، والاختيار والرجوع، وتكامل الطابور مع `MenuController`.
- تم تسجيل المكتبة والاختبار في `CMakeLists.txt`.

**نتيجة التحقق على GitHub Actions — commit `3cab6f804653dcdbef625a0244cd31e7c6923480`:**
- Core validation: SUCCESS.
- اختبارات CTest: 5/5 ناجحة، بما فيها `arab_cars_menu_input_mapper_tests`.
- EBOOT identity tool tests: SUCCESS.
- GoldHEN PRX build: SUCCESS؛ البناء الحالي لم يربط طبقة C++ الجديدة بالـ PRX، بل تحقق من بقاء PRX التشخيصي الحالي قابلاً للبناء.

روابط التحقق:
- Core validation: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48791226022
- PRX build: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48791226101
- EBOOT tests: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48791225941

**حدود هذه المرحلة:** طبقة التحكم والطابور مترابطة ومختبرة على المضيف فقط. لم يتم ربطها بخيط PRX أو Hook إدخال اللعبة، وقناع الأزرار المعاد من mapper غير مطبق على مدخلات GTA. لا يوجد Overlay أو Spawn أو اختبار جهاز جديد، ولا يزال PKG النهائي محجوباً.


## ربط مدخلات اليد بحالة القائمة داخل PRX — 11 ديسمبر 2026

تم تنفيذ طبقة ربط فعلية بين PRX ومنطق القائمة المحمول:

- أضيف `include/menu_runtime_bridge.h` كواجهة C ABI ثابتة بين ملف PRX المكتوب بـ C وطبقة C++.
- أضيف `src/menu_runtime_bridge.cpp` لإنشاء حالة القائمة بأسماء السيارات الأربع المطلوبة، واستقبال عينات أزرار اليد، ودفع أوامرها عبر `GameCommandQueue<64>` إلى `MenuController`.
- أصبح Hook إطار GNM الحالي مستهلكاً للطابور ويحدّث حالة القائمة، ويستطيع استخراج `ArabCarsMenuView` عبر واجهة C ABI. هذا تجهيز للـ renderer وليس رسماً فعلياً.
- تم توصيل عينات `scePadReadState` بالـ mapper في خيط الإدخال.
- أضيف اختبار تكامل `tests/menu_runtime_bridge_tests.cpp` يغطي دورة فتح القائمة والتنقل والتأكيد والرجوع وإغلاقها وأسماء المركبات.
- تم تحديث Makefile ليترجم ملفات C وC++ ومصادر النواة المحمولة، وربط مكتبات libc++ وlibc++abi وlibunwind، وإضافة توافق `__errno_location` مع `__error` في بيئة Orbis.
- تم تحديث فحوص بيئة البناء ومسارات CI حتى تعاد اختبارات PRX عند تعديل ملفات `src/` و`include/`.

**التحقق الآلي على commit `eea063aa2d426325e6eca77697ef5d41ab0a1398`:**
- Core validation: SUCCESS؛ اختبارات CTest عددها 6/6 ناجحة، بما فيها اختبار جسر C ABI.
- GoldHEN PRX build: SUCCESS؛ تم تجميع C وC++ وربطهما وإنشاء `build/device/arab_cars_spawner.prx` ورفع أثر البناء.
- EBOOT identity tool tests: SUCCESS.

روابط النتائج:
- PRX build: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48792825166
- Core validation: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48792825245

**حدود ما تم إثباته:** البناء الآلي لا يثبت تحميل PRX على جهاز PS4. كما أن أزرار اليد تقرأ من خيط polling وتصل إلى حالة القائمة عبر الطابور، لكن قناع الاستهلاك لا يُطبّق على مدخلات GTA لعدم وجود Hook إدخال موثق. الـ GNM hook يستهلك الأوامر ويحدث نموذج القائمة فقط؛ لا يرسم أي بكسلات ولا يعرض Overlay. لا يوجد Spawn أو أصول سيارات أو PKG نهائي، ولم يتم اختبار هذا البناء على جهاز المستخدم.


## فحوص عرض الإطار ومخازن الصورة E2/E3 — 11 ديسمبر 2026

أضيفت أدوات رصد للمرحلة التالية دون تعديل أي بيانات رسومية:

- **E2:** يسجل أول ثماني استدعاءات من `sceGnmSubmitAndFlipCommandBuffers`، بما فيها `videoOutHandle` و`displayBufferIndex` و`flipMode` وعدد قوائم DCB.
- **E3:** تمت إضافة Hook على `sceVideoOutRegisterBuffers` باستخدام التوقيع وبنية `OrbisVideoOutBufferAttribute` من OpenOrbis VideoOut SDK. يسجل أول ثماني عمليات تسجيل، وعناوين أول أربعة buffers، وصيغة البكسل ونمط tiling والأبعاد وpitch. لا يكتب إلى الذاكرة ولا يغير خصائص المخازن.
- أضيف ربط `libSceVideoOut` إلى بناء PRX، مع إزالة الـ Hooks عند تفريغ الإضافة أو فشل إنشاء خيط الإدخال.

نتائج GitHub Actions على commit `ac5ef7fb34a6f17ae8034ea4efc0c9a53c96009f`:
- GoldHEN PRX build: SUCCESS؛ تم تجميع الـ PRX ورفع أثر البناء.
- Core validation: SUCCESS؛ جميع الاختبارات المحمولة 6/6 ناجحة.
- EBOOT identity tool tests: SUCCESS.

روابط التحقق:
- PRX build: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48793471260
- Core validation: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48793470966

**ما تثبته هذه المرحلة:** الكود يبني، ويمكنه رصد بيانات تسجيل buffers واستدعاءات flip إذا وصل الـ Hook إلى هذه العمليات عند تشغيله.

**ما لا تثبته:** لم نختبر الـ PRX على PS4 بعد. قد تكون بعض مخازن اللعبة قد سُجلت قبل تحميل الإضافة، وبالتالي لا يظهر تسجيلها في E3. كما أن معرفة العناوين والـ tiling لا تعني أن الكتابة عليها آمنة. لا يوجد حتى الآن مستطيل مرسوم أو Overlay فعلي أو Spawn أو PKG نهائي.
