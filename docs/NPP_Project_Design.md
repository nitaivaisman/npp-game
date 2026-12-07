# N++ — Project Design (ספר פרויקט N++)

> The planning document for the N++ compiler and bytecode VM, by Nitai Vaisman and Noam Ron
> (תשפ"ז 2026–2027). Converted from the original Google Doc; the template's instruction
> boxes were removed. Images and diagrams from the original are not included.
> Linked sheets (tokens, AST nodes, opcodes): [N++ Lists](https://docs.google.com/spreadsheets/d/1iuIkA5ewp2eW83vaX5cnuFBl2RisRbuh8CLkvQ5WTYQ/edit?usp=sharing) · [Lists - Opcodes.pdf](../Lists%20-%20Opcodes.pdf)

<div dir="rtl">

**צוות:** ניתאי ויסמן, נועם רון · **כיתה:** חדרה י״ב 7 · **ראש צוות:** לידור אילוז

# פרק 1: ייזום

## תיאור כללי
קומפיילר לשפת תכנות חדשה בשם N++, שמייצא קובץ בינארי מותאם אישית שמערכת ההפעלה לא יודעת להריץ. כדי להריץ את קובץ ההרצה הזה, נכין interpreter שיקרא את הוראות הקובץ הבינארי ויריץ אותו (מעין VM).

## מטרת הפרויקט
הפרויקט מאפשר לנו להכין פלטפורמה לתכנות low level בטוח וחכם. כיום תכנות low level רגיל בשפות כמו C/C++ אינו בטוח ומאפשר דליפת זיכרון בקלות. שימוש בשפת תכנות זו יאפשר למתכנתים צעירים לתכנת בבטיחות וללא חשש מדליפת מידע. מה שמניע אותנו לפתח מוצר זה הוא הרצון לייצר שפת תכנות פשוטה, בטוחה ויעילה עבור הקהל הרחב. בנוסף, מחקר והתעמקות בנושא מניעים אותנו.

## קהל היעד
קהל היעד הטבעי של הפרויקט הוא מתכנתים טירונים, חסרי ניסיון, המעוניינים לתכנת ללא דאגות למרות התעסקות בתחום ה-low level והכתיבה ישירה לזיכרון, אשר בדרך כלל כוללת התעסקויות רבות, מסובכות ומסוכנות (הקצאת ושחרור זיכרון, כתיבה למקומות אסורים וכו').

## פתרונות קיימים
כיום יש שפות רבות בתחום ה-low level כמו C/C++. שפות אלה אינן מוגנות כמו מטרתנו. בנוסף, יש שפות low level מוגנות כמו Rust, אך הן דורשות קומפילציה עבור כל ארכיטקטורה בנפרד (x86, ARM וכו'), בשונה משפת התכנות שלנו, אותה ניתן להריץ בעזרת ה-interpreter בכל מחשב ללא שינוי בקובץ הבינארי.

## ליבה טכנולוגית
פרסור וקמפול של קוד בשפה לקובץ הרצה בינארי, והרצת התוכנית בעזרת interpreter.

## טכנולוגיות עיקריות
1. **C++** – נכתוב את התוכנות (compiler, interpreter) ב-C++, המאפשרת שליטה מלאה על הזיכרון וסידור הקוד בעזרת תכנות מונחה עצמים.
2. **CMake** – מערכת בנייה שמאפשרת לקנפג לפרטים את תהליך הבנייה ולעבוד עם IDE רבים, בלי להיות מוגבלים ל-Visual Studio.
3. **Pratt Parsing** – מאפשר שליטה מלאה על השפה, בקלות, ביעילות ובקריאות קוד גבוהה; מאפשר להוסיף אופרטורים משלנו בקלות ולעקוב אחרי שגיאות בצורה פשוטה.

## אתגרים טכנולוגיים ומקורות מידע
1. העמקת השפה עבור מבנים מתקדמים (פונקציות, מבנים, מחלקות) בגלל הצורך בניהול משאבים נפרדים עבורם. נעמיק ב-Pratt Parsing ובניהול הזיכרון, בעזרת הספר [Crafting Interpreters](https://craftinginterpreters.com/contents.html).
2. מימוש garbage collector – ניהול הזיכרון וזיהוי השימוש האחרון במשתנה. ה-GC ייבנה במנגנון mark and sweep (הסבר במסמך החקר וב-Crafting Interpreters).

# פרק 2: אפיון – פיצ'רים ותהליכים עיקריים

## פיצ'ר 1 – Lexer + Parser

### Lexer
**קלט:** קובץ טקסט (מומלץ עם סיומת `.npp`) עם הקוד. **פלט:** וקטור של טוקנים.

**Token** הוא אובייקט שמייצג חלק מהקוד שמשויכת לו משמעות. דוגמאות:
- `PlusToken` – סימן החיבור `+`.
- `IdentifierToken` – שם של אובייקט (משתנה, פונקציה): מתחיל באות באנגלית ומכיל רק אותיות, ספרות ו-`_`.
- `IntToken` – רצף ספרות ללא נקודה.
- `ClassToken` – המילה `class` בדיוק.

כדי שהטוקן יהיה קל ומהיר:
- **TokenType** – enum פשוט של סוג הטוקן.
- **SourceLocation** – שורה ועמודה, לצורך דיווח שגיאות.
- **Token** – סוג, מיקום וערך (lexeme), למשל שם המשתנה ב-Identifier.

**תהליך ה-Tokenization** – ה-Lexer סורק את הטקסט תו-תו ומקבץ לפי כללי השפה:
1. **מילות מפתח ושמות:** סורק מילה עד תו מפריד, ובודק במילון מילות המפתח. אם נמצאה – טוקן מתאים (`if`, `let`); אחרת – Identifier.
2. **אופרטורים וסמלים:** `+`, `(`, `==` וכו'. ה-Lexer תמיד מעדיף את הטוקן הארוך ביותר (`==` הוא `EqualEqualToken` ולא שני `EqualToken`).
3. **ניקוי רעשים:** דילוג על רווחים, טאבים והערות.
4. **ניהול מיקום:** שמירת המיקום ההתחלתי של כל טוקן.

**שגיאות Lexer:** מילה שאינה עומדת בכללי Identifier (תווים מיוחדים, מתחילה בספרה) מעלה שגיאה. אם הייתה שגיאה – המהדר לא ממשיך ל-Parser, אבל ה-Lexer ממשיך עד הסוף כדי למצוא כמה שיותר שגיאות בהרצה אחת.

### Parser
**קלט:** וקטור הטוקנים. **פלט:** עץ תחביר אבסטרקטי (AST).

השפה סטטית – סוגי המשתנים נקבעים בזמן קומפילציה. התחביר המלא ב-[Syntax.md](../Syntax.md).

**AST** הוא מבנה נתונים שמייצג קוד בעזרת עץ. כל הצמתים יורשים מאב אבסטרקטי משותף; למשל, צומת `if` מכיל מצביע לצומת התנאי ורשימת מצביעים לגוף. העץ נמצא ב-heap ומשוחרר רקורסיבית ב-Destructor לאחר ה-Translator. כל צומת שומר את שורת הקוד שלו לצורך שגיאות.

שני סוגי קוד:
- **הצהרות (Statements)** – ללא ערך החזרה: הגדרת משתנים, פונקציות וכו'.
- **ביטויים (Expressions)** – עם ערך החזרה: פעולות חשבון, השוואות וכו'.

**פרסור הצהרות** מבוסס על ציפייה לטוקן הבא. לדוגמה, הגדרת משתנה: `LET` → חייב `IDENTIFIER` → חייב `EQUAL` → ביטוי. הגדרת פונקציה: `FUNC` → `IDENTIFIER` → `LPAREN` → פרמטרים מופרדים בפסיקים → `RPAREN` → `LBRACE` → גוף הצהרות (קריאה רקורסיבית) → `RBRACE`. טוקן לא צפוי מעלה שגיאה.

**פרסור ביטויים – Pratt Parser.** לכל טוקן מוגדרת עוצמה (binding power) שקובעת את סדר הפעולות, ושני מצבים:
- **Nud** – תחילת ביטוי, בלי ערך משמאל.
- **Led** – אמצע ביטוי, מקבל את הערך שמשמאל.

הפרסר "מציץ" על העוצמה של הטוקן הבא; אם היא גבוהה מהעוצמה הנוכחית, הוא מפעיל עליו Led וממשיך רקורסיבית. פונקציות ה-Nud/Led והעוצמות שמורות בטבלאות חיצוניות לטוקן.

| Token | עוצמה |
|---|---|
| מספר, משתנה, `)`, סוף שורה, `:` | 0 |
| `?` | 3 |
| `<` `>` | 4 |
| `+` `-` | 5 |
| `*` `/` | 10 |
| `(` | 15 |

דוגמה – `1 + 2 * 3`: `1` ב-Nud; `+` (עוצמה 5 > 0) יוצר צומת חיבור עם `1` משמאל ומפרסר את הימין בעוצמה 5; `2` ב-Nud; `*` (10 > 5) יוצר צומת כפל עם `2` משמאל ומפרסר את הימין בעוצמה 10; `3` ב-Nud, והביטוי מסתיים (0 < 10). התוצאה: `1 + (2 * 3)`.

דוגמה – `b > a ? 20 : 10 + 30`: `>` (4) יוצר צומת השוואה; בצד ימין `a`, ואז `?` (3) אינו גבוה מ-4 ולכן חוזרים. ברמה העליונה (0) `?` יוצר צומת תנאי עם שלושה חלקים: התנאי, הביטוי עד `:` והביטוי עד סוף השורה.

**שגיאות Parser:** טוקן לא צפוי מעלה שגיאה עם שורה ועמודה, והפרסר ממשיך כדי לאסוף כמה שיותר שגיאות.

## פיצ'ר 2 – Translator + Binary Writer

### Translator
**קלט:** AST אחרי אופטימיזציה. **פלט:** וקטור הוראות Bytecode (opcodes + operands), גודל המחסנית המקסימלי וטבלת קבועים (Constant Pool).

מכיוון שהקובץ הבינארי שלנו לא רץ ישירות על מערכת ההפעלה, אנחנו קובעים בעצמנו את מבנה הקובץ ואת החוקים שלפיהם ה-interpreter עובד. דוגמאות ל-opcodes:
- `PUSH_CONST <index>` – דוחף ערך מה-constant pool.
- `PUSH_LOCAL <index>` – קורא משתנה מקומי למחסנית.
- `STORE_LOCAL <index>` – pop ושמירה במשתנה.
- `JMP_BACK <offset>` – קפיצה אחורה.
- `CMP_LT` – pop לשני ערכים ודחיפת תוצאת ההשוואה.
- `PRINT` – הדפסת הערך העליון.

מחרוזות נשמרות ב-constant pool כאורך + נתונים (למשל `Index 0: Length = 8, Data = "Counter:"`).

**חישוב גודל מחסנית מקסימלי:** כל PUSH מגדיל את העומק ב-1; פעולה בינארית (`ADD`, `CMP_LT`) מקטינה ב-1. ה-Translator עוקב אחרי `currentStackDepth` ו-`maxStackDepth` ומעביר את המקסימום ל-Binary Writer, כך שה-VM מקצה את המחסנית מראש.

**פונקציות מובנות:** קריאה ל-`print`, `input` וכו' מתורגמת ל-`CALL_NATIVE <index>` לפי טבלת פונקציות מובנות.

### Binary Writer
**קלט:** ההוראות, גודל המחסנית וטבלת הקבועים. **פלט:** קובץ בינארי מוכן להרצה.

מבנה הקובץ:
- **Header** – חתימה (`NN\0\0`) ואורך ה-constant pool.
- **Constant Pool** – רצף של אורך + payload לכל קבוע.
- **Bytecode** – מערך opcodes ואופרנדים לפי מילון opcodes זהה בשני הצדדים ([רשימת ה-opcodes](https://docs.google.com/spreadsheets/d/1iuIkA5ewp2eW83vaX5cnuFBl2RisRbuh8CLkvQ5WTYQ/edit?gid=967879180#gid=967879180)).

מספרים נשמרים ב-little endian, בהתאם לרוב המעבדים (x86, x64, ARM).

## פיצ'ר 3 – Interpreter: Stack Based VM
**קלט:** קובץ ההרצה הבינארי. **פלט:** ביצוע התוכנית – הדפסה וקלט לפי הצורך.

**קריאה ראשונית (Deserialization):**
1. אימות החתימה `NN\0\0`.
2. קריאת ה-metadata: constant pool, גודל המחסנית ונקודת הכניסה (`main`).
3. טעינת הקוד לזיכרון.

**המכונה הווירטואלית:** מצביע `ip` מצביע על ההוראה הנוכחית; לולאה ארוכה (switch-case או טבלת מצביעים לפונקציות) מבצעת כל opcode. למשל `push` קורא את הבתים שאחריו ודוחף ערך; `add` שולף שני ערכים, מחבר ודוחף את הסכום.

**פונקציות חיצוניות:** `CALL_NATIVE <index>` (מעט כמו `int 21h` באסמבלי) קורא לפונקציה המקבילה ב-C++ – הדפסה, קלט והקצאת זיכרון. ה-VM תומך בכ-50 opcodes.

**זיכרון המחסנית:** זיכרון מהיר ורציף להעברת פרמטרים, ערכי החזרה ומשתנים מקומיים. אין ברמת ה-VM מושג של בלוק; הקומפיילר מחשב מראש את המקום הדרוש לכל פונקציה. בקריאה לפונקציה: הארגומנטים נדחפים, כתובת החזרה וה-Base Pointer הקודם נשמרים, ומוקצה מקום למשתנים המקומיים. `return` מציב את ערך ההחזרה, משחרר את המסגרת וחוזר.

**זיכרון ה-heap:** ערכים שגודלם נקבע בזמן ריצה נשמרים ב-heap (מפה אינדקס → אובייקט), והמצביע אליהם נשמר במחסנית. ה-Garbage Collector (פיצ'ר 4) מנהל אותו.

**ניהול Call Frame:** אוגר Stack Pointer (ראש המחסנית) ואוגר Base Pointer (תחילת מסגרת הפונקציה, גישה למשתנים לפי offset קבוע). אובייקטי Call Frame נשמרים במחסנית נפרדת ונשלפים ב-`return`.

**ניהול שגיאות:** כל פעולה "מסוכנת" (חילוק, גישה לזיכרון) נבדקת – למשל חילוק ב-0 עוצר את התוכנית עם הודעה מתאימה (ואופציונלית טיפ לתיקון).

**משתנים גלובליים:** נשמרים במפה נפרדת לפי אינדקס, עם opcodes ייעודיים לשליפה ושמירה.

**סוגי משתנים:** `Int`, `Float`, `Bool`, `Pointer`. כל ערך במחסנית הוא אובייקט `Value` שמכיל `ValueType` ו-`union` של הנתונים, כדי שה-VM ידע תמיד על איזה סוג הוא פועל. בגלל ש-`push` מקבל פרמטר באורך משתנה, הוא מפוצל ל-`PUSH_INT`, `PUSH_FLOAT`, `PUSH_BOOL`, `PUSH_POINTER`.

## פיצ'ר 4 – Optimizer + Garbage Collector

### Optimizer
שני שלבים: (1) AST → AST יעיל יותר; (2) רשימת opcodes → רשימה יעילה יותר.

**רמה 1 – אופטימיזציות בסיסיות:**
- **Constant Folding** – חישוב ביטויים קבועים בזמן קומפילציה (`5 + 3` → `8`).
- **Dead Code Elimination** – הסרת קוד בתנאי שתמיד false וקוד אחרי `return`.
- **פישוט אלגברי** – `x * 1 = x`, `x + 0 = x`, `x * 0 = 0`.

**רמה 2 – Function Inlining:** לפונקציות קטנות (getters, פעולות חשבון קצרות) העלות של קריאה (דחיפת פרמטרים, שמירת IP, קפיצה, הקצאת מסגרת, return) גבוהה מהעבודה עצמה. חוקים: עד 20 צמתי AST ולא רקורסיבית. מימוש: שמות ייחודיים למשתני הפונקציה, deep copy של הגוף עם החלפת הפרמטרים, החלפת `return` בביטוי (או `JMP` כשיש כמה), והחלפת צומת הקריאה בבלוק החדש.

**רמה 3 – LICM (Loop-Invariant Code Motion):** הוצאה מהלולאה של חישובים שהתוצאה שלהם לא משתנה בין איטרציות (למשל `vec.size()` בתנאי הלולאה). בודקים שהתוצאה לא תלויה במשתנה שמשתנה בלולאה, ושההוצאה בטוחה (לא זורקת חריגה, לא כותבת לזיכרון; מצביעים שעלולים להצביע לאותו משתנה – aliasing – ופונקציות שמשנות משתנים גלובליים חוסמים את ההוצאה). שלבים:
1. זיהוי הלולאות (dominator trees) ויצירת Preheader לפני כל לולאה.
2. זיהוי הוראות קבועות בלולאה: ערך קבוע, הגדרה מחוץ ללולאה, או הגדרה מהוראה שכבר סומנה כקבועה.
3. בדיקת בטיחות: הוראה טהורה (Pure) שהבלוק שלה שולט (Dominates) על כל יציאות הלולאה.
4. העברה (Hoisting) לסוף ה-Preheader תוך שמירה על סדר התלויות.

### Garbage Collector
**קלט:** כל הזיכרון (מחסנית, קבועים, גלובליים) ורשימה מקושרת של כל הקצאות ה-heap. **פלט:** הרשימה ללא זיכרון שלא ניתן להגיע אליו.

אלגוריתם **Mark-Sweep**:
- **Mark:** עצירת הביצוע ב-ip הנוכחי; מעבר על המחסנית מ-`stack[0]` עד הסוף ועל כל הגלובליים, איסוף כל המצביעים הדינמיים, וסימון כל אובייקט שנמצא (`isMarked = true`).
- **Sweep:** מעבר על ה-heap ומחיקת כל אובייקט שלא סומן.

## פיצ'ר 5 – Linker
**קלט:** אובייקט Module לכל קובץ, שמכיל bytecode, קבועים וטבלאות: **exports** (כל מה שניתן לייצא, שם → מיקום), **imports** (כל שימוש בשם לא מוכר) וטבלת קריאות לקבועים. הטבלאות נבנות כבר בשלב ה-Translator.

**פלט:** תוכנית שלמה – רצף קוד, נקודת כניסה (`main`), גודל מחסנית מקסימלי וטבלת קבועים.

**שלב 1 – טבלת Export גלובלית:** לכל Module שומרים את מיקום ההתחלה שלו בקוד המאוחד; לכל export מחשבים כתובת גלובלית (התחלת המודול + מיקום מקומי). שם כפול מעלה `Duplicate symbol error`.

**שלב 2 – חיבור הקוד:** איחוד כל ה-bytecode לרשימה אחת, ועדכון כל קריאה לקבוע לאינדקס בטבלת הקבועים המשותפת.

**זיהוי נקודת כניסה:** חייבת להיות פונקציית `main` אחת בדיוק – אחרת `more than one entry point` או `no entry point found`.

**שלב 3 – שינוי הכתובות:** לכל import מחפשים בטבלת ה-exports הגלובלית (אם לא נמצא – `Undefined reference error`) ומעדכנים את הכתובת.

**טיפול בשגיאות:** שורת הקוד נשמרת בכל צומת ובטבלאות, כך שהשגיאה מצביעה על הקובץ והשורה המדויקים. בדומה לשלבים האחרים, ה-Linker משלים את השלב הנוכחי כדי לאסוף את כל השגיאות, ואינו ממשיך לשלב הבא אם היו שגיאות.

# טכנולוגיות

| פיצ'ר | טכנולוגיות ושפות תכנות | משאבים חיצוניים |
|---|---|---|
| Compiler: Lexer + Parser | C++, Pratt Parser | אין |
| Compiler: Translator + Binary Writer | C++ | |
| Interpreter: Stack based VM | C++ | |
| Garbage Collector + Optimizer | C++, Mark-Sweep | |
| Linker | C++ | |

**מבנה בסיס נתונים:** אין.

# פרק 3: ארכיטקטורה

## מבט על
1. **Compiler** – ממיר קבצי `.npp` לקובץ הוראות בינארי.
   - **Lexer** – קוד → רשימת טוקנים.
   - **Parser** – טוקנים → AST (Statements Parser, Expressions Parser).
   - **AST Level Optimizer** – אופטימיזציות ברמת ה-AST (למשל קיפול קבועים).
   - **Translator** – AST → opcodes.
   - **Low Level Optimizer** – אופטימיזציות ברמת ה-Bytecode.
   - **Linker** – Linker Scanner (טבלאות ייצוא/ייבוא בשלב ה-Translator) ו-Linker (איחוד לקובץ הרצה יחיד).
   - **Binary Writer** – Consts Table ו-File Writer.
2. **Interpreter** – מריץ את קובץ ההרצה.
   - **File Reader** – קריאת הקובץ, טבלת הקבועים והמידע הנוסף.
   - **Translator** – תרגום הפקודות לפעולות.
   - **Executor** – הרצת כל פקודה.
   - **Garbage Collector** – Mark ו-Sweep.

## התאמה לאפיון

| פיצ'ר | רכיבים |
|---|---|
| Lexer + Parser | קוד מקור → Lexer → טוקנים → Statement / Expression Parser → AST |
| Translator + Binary Writer | AST → Translator → Bytecode → Binary Writer → קובץ בינארי |
| Stack Based VM | קובץ בינארי → File Reader → Translator → Executor |
| Optimizer + Garbage Collector | AST → AST Optimizer → Translator → Low Level Optimizer → Bytecode → Executor → Heap → GC |
| Linker | קבצי מקור → Translator → Linker Scanner → Linker → מבנה קוד מאוחד |

## זרימת נתונים
1. קובץ `.npp`: משתמש → Lexer
2. רשימת טוקנים: Lexer → Parser
3. AST: Parser → AST Level Optimizer → Translator
4. רשימת בתים: Translator → Low Level Optimizer → Linker
5. טבלאות import/export: Linker Scanner → Linker
6. רשימת בתים: Linker → Binary Writer
7. קובץ הרצה בינארי: Binary Writer → VM File Reader
8. רשימת בתים: File Reader → VM Translator
9. opcode ופרמטרים: VM Translator → Executor
10. מחסנית וקבועים: VM → Garbage Collector

# פרק 4: תוכנית עבודה

## משימות ותלויות

| # | פיצ'ר | משימה | תלוי ב- | רכיב |
|---|---|---|---|---|
| 1 | 1 | Defining lexemes for language syntax | – | Lexer |
| 2 | 1 | Code the Lexer's main loop and logic | 1 | Lexer |
| 3 | 1 | Implement the rule "the biggest lexeme wins" | 2 | Lexer |
| 4 | 1 | Code the Nud function for each token (if needed) | 2 | Lexer |
| 5 | 1 | Code the Led function for each token (if needed) | 2 | Lexer |
| 6 | 1 | Implement interface of AST and Statement / Expression fathers | – | Parser |
| 7 | 1 | Implement AST expression objects | 6 | Parser |
| 8 | 1 | Implement AST statement objects | 6 | Parser |
| 9 | 1 | Statement parser: loop, block, if, variable | 8 | Parser |
| 10 | 1 | Statement parser: function, class | 8 | Parser |
| 11 | 1 | Implement expression parser | 7 | Parser |
| 12 | 1 | Implement error handling | 1–11 | Parser |
| 13 | 2 | Compile function for VariableDeclaration | 9 | Translator |
| 14 | 2 | Compile function for BlockStatement | 9 | Translator |
| 15 | 2 | Compile function for IfStatement | 9, 14 | Translator |
| 16 | 2 | Compile function for ForStatement | 9, 14 | Translator |
| 17 | 2 | Compile function for WhileStatement | 9, 14 | Translator |
| 18 | 2 | Compile function for FunctionDeclaration | 10, 14 | Translator |
| 19 | 2 | Compile function for ClassStatement | 10, 14 | Translator |
| 20 | 2 | Compile function for Binary / Unary expressions | – | Translator |
| 21 | 2 | Compile function for AssignmentExpression | – | Translator |
| 22 | 2 | Compile function for CallExpression | – | Translator |
| 23 | 2 | Compile function for Variable<> and Param Node expressions | – | Translator |
| 24 | 2 | Calculate stack size | 1–23 | Translator |
| 25 | 2 | Implement error handling | 1–23 | Translator |
| 26 | 2 | Implement consts table creation | 1–23 | Binary Writer |
| 27 | 2 | Implement file writer | 26 | Binary Writer |
| 28 | 3 | Implement file reader | – | Interpreter |
| 29 | 3 | Implement stack | – | Interpreter |
| 30 | 3 | Implement heap memory | – | Interpreter |
| 31–38 | 3 | Implement opcode execution, sections 1–8 | 29 | Interpreter |
| 39 | 3 | Implement error handling | 28–38 | Interpreter |
| 40 | 4 | Constant folding | – | Optimizer |
| 41 | 4 | Dead code elimination | – | Optimizer |
| 42 | 4 | Algebraic expression simplifier | – | Optimizer |
| 43 | 4 | Inlining checks (is a function worth inlining) | – | Optimizer |
| 44 | 4 | Function inlining | – | Optimizer |
| 45 | 4 | LICM – identify loop structure, create pre-header | – | Optimizer |
| 46 | 4 | LICM – identify loop-invariant instructions | – | Optimizer |
| 47 | 4 | LICM – check hoisting safety | – | Optimizer |
| 48 | 4 | LICM – hoist instructions | – | Optimizer |
| 49 | 4 | Linked list for dynamic memory | – | Garbage Collector |
| 50 | 4 | Mark phase | – | Garbage Collector |
| 51 | 4 | Sweep phase | – | Garbage Collector |
| 52 | 4 | Calls to the garbage collector | – | Garbage Collector |
| 53 | 5 | Export table creation inside Translator | – | Linker |
| 54 | 5 | Import table creation inside Translator | – | Linker |
| 55 | 5 | Global export table | 53 | Linker |
| 56 | 5 | Error handling of global export table merge | 55 | Linker |
| 57 | 5 | Code merger | – | Linker |
| 58 | 5 | Entry point detection | – | Linker |
| 59 | 5 | Address sweep and change | – | Linker |
| 60 | 5 | Error handling of merged code | – | Linker |
| 61 | 5 | User interface using command line arguments | – | UI/UX |

## איטרציות (ספרינטים)
1. **איטרציה 1 – Lexer + Parser:** המרת קובץ `.npp` לטוקנים ואז ל-AST (משימות 1–12). ✅ הושלמה בגרסה 1.0.0.
2. **איטרציה 2 – Translator + Binary Writer:** תרגום ה-AST להוראות וכתיבת הקובץ הבינארי (משימות 13–27).
3. **איטרציה 3 – Interpreter (Stack Based VM):** קריאה והרצה של הקובץ הבינארי, ניהול המחסנית וה-heap (משימות 28–39).
4. **איטרציה 4 – Optimizer + Garbage Collector:** אופטימיזציות ברמת ה-AST וה-Bytecode, ושחרור זיכרון לא נגיש ב-heap (משימות 40–52).
5. **איטרציה 5 – Linker:** חיבור כמה קבצי קוד לקובץ הרצה אחד, וממשק שורת פקודה (משימות 53–61).

</div>
