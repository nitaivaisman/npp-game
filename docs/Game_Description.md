# N++ Game — Project Description

## English

My project is a competitive multiplayer programming game built around N++, a custom programming language that I developed together with its own compiler and garbage-collected virtual machine. Two players connect to a central server and get the same programming challenge, such as a string, array or class problem. Each player writes a solution in N++ and submits it. The server compiles and runs every submission at the same time and checks it against hidden test cases stored in a database. Players see their opponent's progress live, and the first one to pass all the tests wins. Efficiency is measured by the number of instructions executed in the virtual machine, which makes the comparison between solutions precise and fair. There is also a single-player practice mode.

The system uses a multi-client, multi-threaded server that talks to the clients over TCP sockets using a custom encrypted protocol. A pool of worker threads compiles and runs submissions in parallel, and a database stores users, challenges, test cases and match history. The project also uses AI: a language model that is given the N++ language reference provides hints during a match, and it gives failed solutions a 0–100 score for how close they were to the right approach. Its answers come back in a structured JSON format that the server parses and uses in the game logic.

---

<div dir="rtl">

## עברית

הפרויקט שלי הוא משחק תכנות תחרותי מרובה משתתפים, שבנוי סביב N++, שפת תכנות ייחודית שפיתחתי כולל מהדר ומכונה וירטואלית עם מנגנון איסוף זבל. שני שחקנים מתחברים לשרת מרכזי ומקבלים את אותו אתגר תכנותי, למשל בעיה של מחרוזות, מערכים או מחלקות. כל שחקן כותב פתרון ב-N++ ומגיש אותו. השרת מהדר ומריץ את כל ההגשות במקביל ובודק אותן מול מקרי בדיקה נסתרים שנשמרים במסד נתונים. השחקנים רואים בזמן אמת את ההתקדמות של היריב, והראשון שעובר את כל הבדיקות מנצח. היעילות של כל פתרון נמדדת לפי מספר ההוראות שבוצעו במכונה הווירטואלית, וכך ההשוואה בין הפתרונות מדויקת והוגנת. יש גם מצב אימון לשחקן יחיד.

המערכת מבוססת על שרת מרובה לקוחות ומרובה תהליכונים, שמתקשר עם הלקוחות דרך סוקטים ב-TCP בפרוטוקול מוצפן שתכננתי. מאגר של תהליכונים מהדר ומריץ את ההגשות במקביל, ומסד נתונים שומר את המשתמשים, האתגרים, מקרי הבדיקה והיסטוריית המשחקים. בפרויקט משולבת גם בינה מלאכותית: מודל שפה שמקבל את מדריך השפה של N++ נותן רמזים במהלך המשחק, ומעניק לפתרונות שנכשלו ציון בין 0 ל-100 לפי כמה הם היו קרובים לכיוון הנכון. התשובות של המודל חוזרות בפורמט JSON מובנה, שהשרת מפענח ומשתמש בו בלוגיקה של המשחק.

</div>
