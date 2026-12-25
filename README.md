# «Вишня» на IPTV-приставці GX3201Q / GX3211 (C-SKY CK610)

**Автор · Author:** [AHAPXICT](https://github.com/juv4uk)

Як намалювати власне вікно поверх штатного меню приставки uClan Denys H.265 IPTV+, не перепрошиваючи її.

![Вікно «Вишні», зчитане з пам'яті кадру](docs/vikno.png)

*English: drawing directly into the framebuffer of a NationalChip GX3201Q/GX3211 (C-SKY) IPTV box running its stock Linux 2.6.27, without flashing anything.*

## Що є

- `src/fbdump.c` — читає пам'ять графіки у stdout;
- `src/vyshnia_draw.c` — малює вікно на 60 секунд і відновлює пікселі;
- [docs/ekran.md](docs/ekran.md) — де лежить кадр і як зібрати програми;
- [docs/gxav.md](docs/gxav.md) — що відомо про драйвер `/dev/gxav0`;
- [docs/kompilyator.md](docs/kompilyator.md) — чого Вишня вимагає від компілятора.

## Увага

Потрібен root-доступ до **власного** пристрою. Програми пишуть у фізичну пам'ять: адреси перевірені лише на одному екземплярі, на іншій прошивці вони можуть бути іншими, і помилка здатна повісити приставку. Спершу перевірте в `/proc/cmdline` та `/proc/<pid штатної програми>/maps`. У флеш-пам'ять нічого не записується.

Проєкт «Вишня»: <https://github.com/juv4uk/wsm-desktop>.

## Ліцензія

**Авторство.** Авторська робота в цьому репозиторії є виключно роботою AHAPXICT. Автор не дозволяє применшувати його внесок у розвиток наук і технологій або приписувати його роботу машині чи іншій людині.

**Authorship.** The authored work in this repository is solely the work of AHAPXICT. The author does not permit belittling this contribution to science and technology, or attributing the work to a machine or to another person.

**Виправлення історичної атрибуції.** Машини й програмні інструменти не мають суб'єктності та не можуть бути авторами або співавторами. Публічний реєстр пояснює цей принцип і наводить перевірені історичні випадки: [виправлення атрибуції](https://github.com/juv4uk/pravda/blob/master/docs/AUTHORSHIP-CORRECTIONS-2026-12-23.md).

Наша робота — під [ВОЛЬНОСТЯМИ](LICENSE) (`LicenseRef-VOLNOSTI`). Прошивка, драйвери та назви виробника тут не поширюються й належать їхнім власникам.
