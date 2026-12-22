# «Вишня» на IPTV-приставці GX3201Q / GX3211 (C-SKY CK610)

Як намалювати власне вікно поверх штатного меню приставки uClan Denys H.265 IPTV+, не перепрошиваючи її.

![Вікно «Вишні», зчитане з пам'яті кадру](docs/vikno.png)

*English: drawing directly into the framebuffer of a NationalChip GX3201Q/GX3211 (C-SKY) IPTV box running its stock Linux 2.6.27, without flashing anything.*

## Що є

- `src/fbdump.c` — читає пам'ять графіки у stdout;
- `src/vyshnia_draw.c` — малює вікно на 60 секунд і відновлює пікселі;
- [docs/ekran.md](docs/ekran.md) — де лежить кадр і як зібрати програми;
- [docs/gxav.md](docs/gxav.md) — що відомо про драйвер `/dev/gxav0`.

## Увага

Потрібен root-доступ до **власного** пристрою. Програми пишуть у фізичну пам'ять: адреси перевірені лише на одному екземплярі, на іншій прошивці вони можуть бути іншими, і помилка здатна повісити приставку. Спершу перевірте в `/proc/cmdline` та `/proc/<pid штатної програми>/maps`. У флеш-пам'ять нічого не записується.

Проєкт «Вишня»: <https://github.com/juv4uk/wsm-desktop>.

## Ліцензія

Наша робота — під [ВОЛЬНОСТЯМИ](LICENSE) (`LicenseRef-VOLNOSTI`). Прошивка, драйвери та назви виробника тут не поширюються й належать їхнім власникам.
