# مرشحو المركبات الأصلية داخل GTA V — تدقيق أولي

التاريخ: 2026-12-11

هذا الملف يفرّق بين **موديل أصلي موجود ضمن مركبات GTA V** وبين **موديل إضافي مخصص**. أسماء الموديلات أدناه مرشحات تقريبية مستندة إلى قواعد بيانات المركبات العامة؛ لا تعني أنها سيارات مطابقة 1:1، ولا تثبت بعد إمكانية تحميلها في Story Mode على CUSA00419 / 1.57.

| السيارة المطلوبة | أقرب مرشح أصلي في GTA V | Model ID | درجة المطابقة | ملاحظات |
|---|---|---|---|---|
| نيسان باترول | Annis Hellion | `hellion` | تقريبية | مستوحاة من Nissan Patrol Safari Y6 مع خلط تصميمي آخر؛ ليست باترول مطابقاً. |
| تويوتا هايلكس | Karin Everon | `everon` | تقريبية | مستوحاة من Toyota Hilux AT37؛ خيار أحدث/معدل. Karin Rebel (`rebel`) مرشح بديل أقدم مستوحى من Hilux. |
| مرسيدس G63 | Benefactor Dubsta 6x6 | `dubsta3` | تقريبية | مستوحاة من Mercedes-Benz G63 6x6؛ أما Dubsta (`dubsta`) فيحاكي G-Class عادية أكثر. |
| لاندكروزر 300 | لا يوجد مرشح مطابق موثق | — | غير متوفر | لم أجد دليلاً كافياً على موديل أصلي في اللعبة يمثل Land Cruiser 300 تحديداً؛ يلزم موديل إضافي مخصص أو اعتماد بديل شكلي بعد موافقتك. |

## ما الذي ثبت وما الذي لم يثبت

- قواعد بيانات المركبات تصف Annis Hellion بأنها مستوحاة من Nissan Patrol Safari Y6، وتذكر معرّفها `hellion`.
- تصف Karin Everon بأنها مستوحاة من Toyota Hilux AT37، ومعرّفها `everon`. كما أن Karin Rebel مستوحاة من Hilux أقدم.
- تصف Benefactor Dubsta 6x6 بأنها مستوحاة من Mercedes-Benz G63 6x6، ومعرّفها `dubsta3`.
- هذه المطابقات هي إلهام تصميمي وليست سيارات مرخصة أو نسخاً مطابقة.
- لم يتم بعد تشغيل أي من هذه الموديلات عبر VOID أو عبر مشروع ARAB CARS SPAWNER على جهاز PS4.
- لم يتم إثبات توافر كل موديل في Story Mode على نسخة CUSA00419 / 1.57، ولا يجوز تحويل المرشحين إلى قائمة Spawn نهائية قبل اختبار `IS_MODEL_IN_CDIMAGE`, `IS_MODEL_VALID`, و`IS_MODEL_A_VEHICLE` في بيئة اللعبة المستهدفة.
- لا توجد ملفات موديلات مخصصة للاندكروزر 300 أو بقية السيارات في مستودع المشروع حالياً.

## القرار الهندسي الحالي

يمكن استخدام المرشحين الثلاثة كخيار **Stock fallback** فقط بعد اختبارهم داخل اللعبة وموافقة صاحب المشروع على كونها بدائل تقريبية. لا تستبدل هذه المرشحات أسماء السيارات المطلوبة في الكتالوج ولا تُعرض على أنها موديلات مخصصة. تبقى السيارات الأربع المطلوبة غير مكتملة إلى أن تتوفر أصول PS4 متوافقة ومسموح بإعادة توزيعها، أو يوافق صاحب المشروع صراحة على البدائل الأصلية.

## المصادر

- GTABase — Annis Hellion: https://www.gtabase.com/grand-theft-auto-v/vehicles/hellion
- GTABase — Karin Everon: https://www.gtabase.com/grand-theft-auto-v/vehicles/everon
- GTABase — Benefactor Dubsta 6x6: https://www.gtabase.com/grand-theft-auto-v/vehicles/benefactor-dubsta-6x6
- GTABase — Benefactor Dubsta: https://www.gtabase.com/grand-theft-auto-v/vehicles/benefactor-dubsta
- GTABase — JDM vehicle list (includes Karin Rebel inspiration): https://www.gtabase.com/grand-theft-auto-v/guides/list-of-vehicles-in-gta-5-gta-online-by-feature?feature=jdm
