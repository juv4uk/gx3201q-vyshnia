# Екран приставки

Перевірено 22.12.2026 на uClan Denys H.265 IPTV+: NationalChip GX3201Q (`chip_id` 0x3211), C-SKY CK610MA (ABI v1, little-endian, без FPU), Linux 2.6.27.55.

## Де пікселі

- Ядро запускається з `mem=136M videomem=80M fbmem=40M`.
- `/dev/fb*` немає. Штатна програма `out.elf` відображає `/dev/gxav0`: 40 МіБ з фізичної адреси `0x1d800000`.
- На її початку лежить видимий кадр меню: **1280×720, 4 байти на піксель у порядку B, G, R, A, крок рядка 5120**.
- `read()` з `/dev/mem` тут повертає `Bad address`; працює `mmap2` на `/dev/mem`.
- Зі зміщення `0xb00000` є ще дані з кроком 7680; їх не розібрано.

## Збірка

Крос-компілятор C-SKY (перевірено з gcc 6.3.0, `csky-linux-uclibc-gcc`) сюди не входить. Бінарник із його libc на цьому старому ядрі падає, тому програми зібрані без libc, із системними викликами напряму, а заголовок ELF виправляється: `e_machine=0x27`, `e_flags=0x10002002`.

```sh
CSKY_BIN=/шлях/bin sh src/build.sh
ssh root@АДРЕСА 'cat > /tmp/draw && chmod 755 /tmp/draw && /tmp/draw' < src/vyshnia_draw.elf
ssh root@АДРЕСА 'cat > /tmp/dump && chmod 755 /tmp/dump' < src/fbdump.elf
ssh root@АДРЕСА /tmp/dump > frame.raw
```

## Чого ще не перевірено

Як вікно виглядає на під'єднаному телевізорі (результат дивилися знімком пам'яті кадру), подвійна буферизація, коли `out.elf` перемальовує екран, і пульт (`/dev/gxirr0`).
