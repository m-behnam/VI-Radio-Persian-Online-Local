<div align="center">

# VI-Radio Persian Online & Local

**پیلود مستقل رادیو آنلاین فارسی + پخش موزیک لوکال برای GTA VI روی PS5**

[![Version](https://img.shields.io/badge/version-v1.1.0--p2.1.2-ff2e93?style=flat-square)](#)
[![PS5 Firmware](https://img.shields.io/badge/PS5_FW-5.00_to_14.42-00d4ff?style=flat-square)](#)
[![Game Version](https://img.shields.io/badge/GTA_VI-01.002.001_%7C_01.003.001-8a2be2?style=flat-square)](#)
[![Streaming](https://img.shields.io/badge/engine-POSIX_TCP_HTTP%2F1.1-00c853?style=flat-square)](#)
[![License](https://img.shields.io/badge/license-GPL--3.0-blue?style=flat-square)](LICENSE)

> بر پایه [`DrJPEG/vi-radio`](https://github.com/DrJPEG/vi-radio) (`v1.1.0`) — **توسعه، بهینه‌سازی، افزودن رادیو آنلاین فارسی، کاورهای اختصاصی و سازگاری کامل با `14.42` توسط [`m-behnam`](https://github.com/m-behnam)**

[**English (README.md)**](README.md) • **فارسی**

<br>

| بخش آنلاین (`Persian On Air`) | کاور پیش‌فرض لوکال (`LOCAL`) |
| :---: | :---: |
| <img src="persian-on-air-cover.png" width="128" height="128" alt="Persian On Air Cover"> | <img src="local-default-cover.png" width="128" height="128" alt="Local Default Cover"> |

</div>

<div dir="rtl">

---

## اسکرین‌شات‌ها و ویدئوی دمو (تست واقعی روی PS5 `14.42` کنار فارسی‌ساز `PS5Farsisaz`)

<div align="center">

**بخش آنلاین (`Persian On Air`) — نمایش مستقیم نام ایستگاه، آهنگ و راهنمای دکمه‌ها**
<br>
<img src="media/preview-online.jpg" width="760" alt="Persian On Air In-Game Radio HUD">

<br>

**بخش لوکال (`LOCAL`) — نمایش مستقیم نام پوشه، آهنگ، خواننده و راهنمای دکمه‌ها**
<br>
<img src="media/preview-local.jpg" width="760" alt="Local Custom Radio In-Game HUD">

<br>

**نمای کامل داخل بازی — هماهنگی ۱۰۰٪ کنار فارسی‌ساز `PS5Farsisaz`**
<br>
<img src="media/preview-full.jpg" width="760" alt="Full In-Game View with PS5Farsisaz">

<br>

**دموی زنده تعویض ایستگاه‌ها و بخش لوکال / آنلاین**
<br>
<img src="media/demo-switch.gif" width="760" alt="Live Channel and Playlist Switching Demo">

<br>

[![دانلود / مشاهده ویدئوی دمو](https://img.shields.io/badge/▶_مشاهده_/_دانلود_ویدئوی_دمو-MP4_(30MB)-ff2e93?style=for-the-badge)](https://github.com/m-behnam/VI-Radio-Persian-Online-Local/releases/download/v1.1.0-p2.1/VI-Radio-Persian-Online-Local-v1.1.0-p2.1-Demo.mp4)

</div>

---

## ویژگی‌ها

- **دو بخش کامل داخل پخش رادیو بازی (`Custom`):**
  - **بخش آنلاین (`Persian On Air`):** استریم زنده ۸ ایستگاه موسیقی فارسی با کیفیت بالا (بدون نیاز به کامپیوتر، بدون Cloudflare و بدون `libSceHttp2` / `libSceSsl`).
  - **بخش لوکال (`Local`):** پخش فایل‌های `MP3 / FLAC / OGG / WAV` از داخل حافظه PS5 یا فلش USB با کاور اختصاصی هر پوشه (و نمایش خودکار کاور نئونی **`LOCAL`** در صورت نبود تصویر در پوشه).
- **موتور شبکه فوق‌سبک و پایدار (`POSIX TCP Socket HTTP/1.1`):**
  - حذف کامل وابستگی به `libSceHttp2` و `libSceSsl` برای جلوگیری از هنگ و کرنل پنیک روی PS5.
  - پشتیبانی خودکار از ریدایرکت (`301` / `302`)، دیکدر استریمینگ `Transfer-Encoding: chunked` در `HTTP/1.1`، تایم‌اوت ۵ ثانیه‌ای و وقفه امن ۲ ثانیه‌ای در صورت قطع اینترنت (بدون کرش یا پرشدن لاگ).
  - بافر حلقه‌ای `512 KB` در ترد پس‌زمینه + لغو آنی (`shutdown`/`close`) موقع تعویض ایستگاه.
- **نمایش مستقیم نام آهنگ، ایستگاه و راهنمای دکمه‌ها زیر کاور رادیو + هماهنگی کامل با فارسی‌ساز `PS5Farsisaz`:**
  - نام ایستگاه/پلی‌لیست، نام آهنگ و خواننده (`Icy-MetaData` / تگ صوتی) و راهنمای دکمه‌ها (`L2 / R2 Skip Song | □ / ○ Prev / Next Playlist`) به‌صورت **مستقیم و نیتیو زیر کاور داخل پخش رادیو** نمایش داده می‌شوند — حتی زمانی که فارسی‌ساز **`PS5Farsisaz`** (`ps5farsisaz.ir`) فعال است!
  - با استفاده از یک `vtable` اختصاصی فقط برای آبجکت متنی رادیوی ما، تمام منوها، زیرنویس‌ها و سایر ایستگاه‌های رادیویی بازی همچنان **۱۰۰٪ فارسی** می‌مانند و بدون توجه به ترتیب اجرای پیلودها هیچ تداخلی ایجاد نمی‌شود.
  - اعلان سیستمی PS5 (`toast_song`) به‌صورت پیش‌فرض خاموش شده (`0`) تا مزاحمتی ایجاد نکند (در صورت تمایل با `toast_song=1` در `vi-radio.txt` قابل فعال‌سازی است).
- **کاورهای اختصاصی نئونی تعبیه‌شده:**
  - `PERSIAN ON AIR` (`128×128` RGBA) برای ایستگاه‌های آنلاین فارسی.
  - `LOCAL` (`128×128` RGBA) به‌عنوان کاور پیش‌فرض برای پوشه‌های لوکال بدون تصویر.
- **سازگاری کامل با تمامی نسخه‌های فریمور `5.00` تا `14.42` (از جمله کل سری `14.xx`) و دو نسخه بازی:**
  - هر سه `ELF` داخلی و خارجی با `crt1.o` به‌روز (`ps5-payload-dev/sdk`) بیلد شده‌اند و تمام نسخه‌های شناخته‌شده تا `14.42` را پوشش می‌دهند.
  - **تست عملی:** این نسخه فقط روی فریمور **`14.42`** (با بازی **`01.003.001`**) تست شده و روی سایر نسخه‌ها تست نشده است؛ اما طبق تنظیمات و آفست‌های `crt1.o` داخل پیلود، باید با بقیه نسخه‌های `5.00` تا `14.42` نیز هماهنگ باشد.
  - تشخیص خودکار نسخه بازی **`01.002.001`** و **`01.003.001`** (`PPSA38500` / `PPSA01547`) در زمان اجرا.

---

## کنترل‌ها (وقتی پخش رادیو باز است)

| دکمه | عملکرد |
| :--- | :--- |
| **`Square` / `Circle`** *(مربع / دایره)* | جابه‌جایی زنده بین بخش **لوکال (`Local`)** و **آنلاین (`Persian On Air`)** |
| **`L2` / `R2`** | در بخش لوکال: آهنگ قبلی / بعدی — در بخش آنلاین: ایستگاه قبلی / بعدی |
| **`L3` + `D-pad Left` / `Right`** | آهنگ / ایستگاه قبلی / بعدی وقتی پخش رادیو بسته است |

*(در فایل `/data/vi-radio/vi-radio.txt` می‌توانید با `playlist_button=1` دکمه‌های تغییر پلی‌لیست را روی `L3` / `R3` بگذارید.)*

---

## ایستگاه‌های فارسی پیش‌فرض (`Persian On Air`)

همه ۸ ایستگاه با **`HTTP 200` / `302`** و فرمت خالص **`audio/mpeg` (`MP3`)** تست و تأیید شده‌اند:

| # | نام ایستگاه | سبک / توضیح | کیفیت | لینک استریم (`http://`) |
| :---: | :--- | :--- | :---: | :--- |
| 1 | **Radio Faaz** | پاپ و میکس فارسی | `128k` | `http://www.radiofaaz.com/proxy.php/stream` |
| 2 | **Persian Vibe 192k** | پاپ و وایب مدرن فارسی | `192k` | `http://radio.aydayazdani.com/stream` |
| 3 | **Radio Ava 192k** | پاپ و موسیقی فارسی | `192k` | `http://play.markaradyo.com:8002/stream` |
| 4 | **Radio Phungi Rap** | رپ فارسی / هیپ‌هاپ (`سرور .ir`) | `192k` | `http://radio.phungi.ir:8020/hiphop.mp3` |
| 5 | **RadioSimorgh 128k** | موسیقی اصیل و سنتی ایرانی | `128k` | `http://stream.zeno.fm/9svfnobkrxrvv` |
| 6 | **Radio Yar Plus2** | پاپ فارسی | `128k` | `http://stream.zeno.fm/yxemzpoaocavv` |
| 7 | **Radio Phungi Pop** | پاپ و هیت‌های روز (`سرور .ir`) | `192k` | `http://radio.phungi.ir:8060/pop.mp3` |
| 8 | **Radio Sarcheshmeh** | پاپ و نوستالژی فارسی | `128k` | `http://sarcheshmeh.icdndhcp.com:18452/stream` |

برای افزودن یا ویرایش ایستگاه‌های دلخواه، فایل `/data/vi-radio-online/stations_v2.txt` را با فرمت زیر ویرایش کنید:
```text
Station Name|http://your-stream-url/stream
```

---

## راهنمای نصب روی PS5

> **توصیه مهم قبل از اتصال به اینترنت (برای بخش آنلاین):**
> پیشنهاد می‌شود قبل از وصل کردن کنسول به اینترنت، حتماً **[nanoDNS](https://github.com/drakmor/nanoDNS)** را نصب و فعال کنید تا از آپدیت‌شدن ناخواسته فریمور کنسول جلوگیری شود.

### روش ۱: نصب از طریق `PS5 Payload Manager`
1. برنامه **PS5 Payload Manager** را روی PS5 باز کنید.
2. از بخش **Settings** گزینه **Multiple / Third-Party Payload Sources** را فعال کنید.
3. وارد **Manage Sources → + Add Source** شوید و لینک خام `repo.json` را اضافه کنید:
   ```text
   https://raw.githubusercontent.com/m-behnam/VI-Radio-Persian-Online-Local/main/repo.json
   ```
4. پیلود **`VI-Radio Persian Online&Local`** را مستقیم از لیست نصب و آپدیت کنید.

### روش ۲: نصب دستی
1. فایل **`VI-Radio-Persian-Online-Local-v1.1.0-p2.1.2.elf`** را (قبل از اجرای بازی) از طریق Payload Manager یا `elfldr` (پورت `9021`) به PS5 ارسال کنید.
   - *(مهم: هم‌زمان نسخه قدیمی `vi-radio` را اجرا نکنید.)*
2. برای موزیک لوکال، آهنگ‌ها را در `/data/vi-radio/music/<PlaylistName>/` (یا `USB:/radio/`) بریزید. اگر داخل پوشه `cover.png` یا `cover.jpg` بگذارید، همان نمایش داده می‌شود؛ در غیر این صورت کاور نئونی **`LOCAL`** به‌صورت خودکار نمایش داده می‌شود.
3. بازی را اجرا کنید، سوار ماشین شوید، پخش رادیو را باز کنید (`D-pad Left`) و ایستگاه **`Custom`** را انتخاب کنید.

---

## تنظیمات (`/data/vi-radio/vi-radio.txt`)

| کلید | مقادیر | توضیح |
| :--- | :---: | :--- |
| `mode` | `car` \| `always` | `car`: فقط داخل ماشین (پیش‌فرض) — `always`: همه‌جا |
| `shuffle` | `1` \| `0` | پخش تصادفی آهنگ‌های لوکال |
| `volume` | `0..100` | بلندی صدا (پیش‌فرض `100`) |
| `autostart` | `0` \| `1` | شروع خودکار پس از اجرای بازی |
| `loudness` | `-12` \| `0` | یکسان‌سازی بلندی صدا (`0` = خاموش) |
| `tags` | `1` \| `0` | خواندن نام آهنگ/خواننده از تگ فایل |
| `playlist_button` | `0` \| `1` | `0`: مربع/دایره (پیش‌فرض) — `1`: `L3` / `R3` |
| `toast_song` | `0` \| `1` | نمایش اعلان اختیاری PS5 برای نام ایستگاه/آهنگ (پیش‌فرض `0`) |

---

## ساختار فایل‌ها

```text
VI-Radio-Persian-Online-Local/
├── src/                      # سورس کامل و اصلاح‌شده پیلود و پخش‌کننده رادیو
├── tools/                    # اسکریپت‌های کمکی بیلد و Payload Manager
├── media/                    # اسکرین‌شات‌های واقعی داخل بازی و GIF دمو
├── build_all.ps1             # اسکریپت اصلی بیلد پیلود
├── repo.json                 # فایل معرفی ریپو برای PS5 Payload Manager
├── icons.json                # آیکون‌های Payload Manager
├── persian-on-air-cover.png  # پیش‌نمایش کاور آنلاین (128x128)
├── local-default-cover.png   # پیش‌نمایش کاور پیش‌فرض لوکال (128x128)
├── CHANGELOG.md              # تاریخچه تغییرات نسخه‌ها
├── SHA256.txt                # هش‌های SHA256 و مشخصات فنی بیلد
├── README.md                 # راهنمای انگلیسی
├── README_Fa.md              # راهنمای فارسی (همین فایل)
└── LICENSE                   # لایسنس GPL-3.0
```

> **نکته:** فایل پیلود آماده (`VI-Radio-Persian-Online-Local-v1.1.0-p2.1.2.elf`) و ویدئوی کامل دمو (`MP4`) در بخش [Releases گیت‌هاب](https://github.com/m-behnam/VI-Radio-Persian-Online-Local/releases/latest) قرار دارند.

---

## تأیید فنی و ایمنی (`v1.1.0-p2.1.2`)

- **ثابت‌های فریمور `14.42`:** `0x14230000` (**3×**)، `0x14400000` (**3×**) و `0x14420000` (**3×**) — تأییدشده در هر سه `ELF`.
- **کتابخانه‌های `vi-radio-pl.elf`:** فقط `libkernel_web.sprx`، `libSceLibcInternal.sprx` و `libSceNet.sprx` (کاملاً بدون `libSceHttp2` و `libSceSsl`).
- **تست واقعی استریم‌ها و PS5 (`14.42` / `01.003.001`):** تمام ۸ ایستگاه با `HTTP 200 [POSIX TCP]` (`audio/mpeg` استریو + دیکدر `chunked`) تأیید شدند، پخش پیوسته با **`0`** افت بافر جدید (`under`) تأیید شد و تمام `verifier`های سورس پاس شدند.
- همیشه هش فایل را با [SHA256.txt](SHA256.txt) تطبیق دهید و قبل از اولین تست از سیوهای بازی بکاپ بگیرید.

---

## سازندگان و لایسنس

- **پروژه پایه:** [`DrJPEG/vi-radio`](https://github.com/DrJPEG/vi-radio) (`v1.1.0`) — برگرفته از `VI-Patch` — لایسنس **`GPL-3.0`** ([LICENSE](LICENSE))
- **نسخه آنلاین فارسی (`v1.1.0-p2.1.2`):** [`m-behnam`](https://github.com/m-behnam)
  - استریم مستقیم `POSIX TCP HTTP/1.1` با پشتیبانی از `Transfer-Encoding: chunked` (حذف کامل `libSceHttp2`/`libSceSsl`)
  - ۸ ایستگاه فارسی تست‌شده و فایل تنظیمات `/data/vi-radio-online/stations_v2.txt`
  - طراحی و تعبیه کاورهای نئونی **`PERSIAN ON AIR`** و **`LOCAL`** (`128×128`)
  - نمایش نیتیو نام آهنگ، ایستگاه و راهنمای دکمه‌ها زیر کاور رادیو با هماهنگی کامل کنار `PS5Farsisaz`
  - بیلد کامل هر سه `ELF` با `crt1.o` به‌روز برای فریمور تا `14.42`

</div>
