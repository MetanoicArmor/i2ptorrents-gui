<h1 align="center">Дисклеймер</h1>

<p align="center">
  <b>Отношение автора к анонимности.</b>
</p>

<h2 align="center">Анонимность потворствует блядству, Человек должен отвечать за свой интерес, слова и поступки. Без сформированых понятий о порядочности и чести анонимность носит самый недушеполезный характер.</h2>

<p align="center">
  <img src="docs/anonymity-disclaimer.gif" alt="Анонимность потворствует блядству, Человек должен отвечать за свой интерес, слова и поступки. Без сформированых понятий о порядочности и чести анонимность носит самый недушеполезный характер." width="920" />
</p>

<p align="center">
  <a href="#en"><strong>English</strong></a>
  &nbsp;·&nbsp;
  <a href="#ru"><strong>Русский</strong></a>
</p>

<p align="center">
  <img src="image.png" alt="I2P Torrents" width="160" />
</p>

<h1 align="center">I2P Torrents</h1>

<p align="center">
  Cross-platform desktop GUI for the built-in <a href="https://i2pd.website">i2pd</a> torrent client<br>
  Кроссплатформенный GUI для встроенного torrent-клиента <a href="https://i2pd.website">i2pd</a>
</p>

<p align="center">
  <img src="screenshots/screenshot1.png" alt="I2P Torrents — torrent list" width="720" />
  <br>
  <em>Torrent list</em>
</p>

<p align="center">
  <img src="screenshots/screenshot2.png" alt="I2P Torrents — create torrent" width="720" />
  <br>
  <em>Create torrent</em>
</p>

<p align="center">
  <img src="screenshots/screenshot3.png" alt="I2P Torrents — tunnels.conf example" width="720" />
  <br>
  <em>Settings · Example tunnels.conf</em>
</p>

<p align="center">
  <img src="screenshots/screenshot4.png" alt="I2P Torrents — Postman catalog" width="720" />
  <br>
  <em>Postman catalog</em>
</p>

---

<a id="en"></a>

## English

<p align="right"><a href="#ru">Русский →</a></p>

A desktop client for i2pd’s torrent tunnel, built with **C++17** and **Qt 6 Widgets**. The UI follows the look of [I2PChat-ng](https://github.com/MetanoicArmor/I2PChat-ng): light and night themes, cards, a compact sidebar, and native behaviour on Linux, Windows, and macOS.

### Downloads & package managers

Binaries: [**Releases**](https://github.com/MetanoicArmor/i2ptorrents-gui/releases/latest) (Windows zip, Linux AppImage/`.deb`/`.rpm`, macOS `.app` zip). Packaging templates: [`packaging/`](packaging/).

| Platform | Install |
| --- | --- |
| **macOS** (Homebrew) | `brew install --cask metanoicarmor/i2ptorrents/i2ptorrents` |
| **Windows** (winget) | `winget install MetanoicArmor.I2PTorrents` *(after the winget-pkgs PR merges)* |
| **Arch** (AUR) | `yay -S i2ptorrents-bin` *(after the AUR package is published)* |
| **Linux** (Flatpak) | Template in [`packaging/flatpak/`](packaging/flatpak/) for Flathub |
| **Debian/Fedora** | `.deb` / `.rpm` attached to each release |

Needs a running **i2pd** with a `type=torrents` tunnel (see below).

### Requirements

- **i2pd** with torrent RPC (openssl branch / build newer than 2.61.0; Boost ≥ 1.81)
- **Qt 6** (Widgets + Network)
- **CMake** ≥ 3.16 and a C++17 toolchain (MSVC, Clang, or GCC)

### Install i2pd + torrents tunnel

1. Install [i2pd](https://i2pd.website) for your OS.
2. Add a torrents section to `tunnels.conf`:

```ini
[MyTorrents]
type=torrents
trackers=http://tracker2.postman.i2p/announce.php,http://opentracker.dg2.i2p/a,http://opentracker.r4sas.i2p/announce,http://opentracker.simp.i2p/a,http://tracker.eeptorrent.i2p/a,http://opentracker.fattydove.i2p/a,http://opentracker-actix.i2p/announce,http://opentracker.bt.i2p/a,http://vern.i2p:6969/announce,http://atia.i2p/announce,http://sigmatracker.i2p/a,http://opentracker.skank.i2p/a,http://omitracker.i2p/announce,http://psa.i2p/a,http://tracker.nyaa2p.i2p/announce,udp://opentracker.dg2.i2p:6969,udp://tracker.insulaocculta.i2p:6969
torrentsdir=/path/to/torrents
rpcport=9191
rpcpath=mytorrents
rpcauth=true
rpcuser=i2ptorrents
rpcpass=change-me
dht=true
dhtfile=torrents.dht
```

Keep Postman first; the extra I2P opentrackers help swarms find more peers. Create `torrentsdir` and ensure the i2pd process can write to it. The GUI can later overwrite `rpcport`, `rpcpath`, `torrentsdir`, `trackers`, and the RPC login from Settings.

**Where `tunnels.conf` usually lives**

| OS | Paths (a writable file with `type=torrents` wins) |
| --- | --- |
| Windows | `%APPDATA%\i2pd\tunnels.conf`, `%ProgramData%\i2pd\tunnels.conf` (service) |
| macOS | `~/Library/Application Support/i2pd/tunnels.conf`, `~/.i2pd/tunnels.conf` |
| Linux | `~/.i2pd/tunnels.conf`, `/var/lib/i2pd/tunnels.conf` (service), `/etc/i2pd/tunnels.conf`, `tunnels.d`, `tunnels.conf.d` |

3. Restart i2pd.
4. Check RPC:

```bash
curl -sS -X POST http://127.0.0.1:9191/mytorrents/rpc/ \
  -H 'Content-Type: application/json' \
  -d '{"method":"torrent-get","arguments":{"fields":["id","name"]},"tag":1}'
```

The GUI turns `http://127.0.0.1:9191/mytorrents` into `/mytorrents/rpc/`.
RPC stays on loopback (`localhost`, `127.0.0.0/8`, `::1`). With `rpcauth=true`, the GUI sends HTTP Basic for that tunnel.

#### Linux notes (system i2pd)

On most distros the **system** `i2pd` service runs as user `i2pd`. Prefer `torrentsdir=/home/i2pd/torrents` (not a path under your login home).

```bash
sudo mkdir -p /home/i2pd/torrents
sudo chown -R i2pd:i2pd /home/i2pd
```

If the unit sets `ProtectHome=true`, add a drop-in so the service can see that directory:

```bash
sudo mkdir -p /etc/systemd/system/i2pd.service.d
sudo tee /etc/systemd/system/i2pd.service.d/torrents.conf <<'EOF'
[Service]
ProtectHome=no
EOF
sudo systemctl daemon-reload
sudo systemctl restart i2pd
ss -tln | grep 9191
```

For offline fallback (RPC down), give your user write access, for example:

```bash
sudo usermod -aG i2pd "$USER"
sudo chmod 775 /home/i2pd/torrents
# log out and back in
```

If port `9191` stays closed, check `/var/lib/i2pd/i2pd.log` for `Permission denied` / `Can't create torrents RPC server`.

### Install I2P Torrents GUI

Active code is in `cpp/`, `native/`, and `tests/`. The legacy `src/` Rust tree is not built by CMake.

#### Windows

Needs Visual Studio C++ Build Tools (MSVC) and Qt 6.

```powershell
# once per machine — installs Qt 6.8.3 MSVC kit if missing (Python 3 + network)
.\scripts\setup-windows-dev.ps1 -InstallQt

# or point at an existing kit:
# .\scripts\setup-windows-dev.ps1 -QtDir 'C:\Qt\6.8.3\msvc2022_64'

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
.\build\bin\Release\I2PTorrents.exe
```

Release package:

```powershell
.\build-windows.ps1
```

Result: `dist\I2PTorrents\I2PTorrents.exe` and `I2PTorrents-windows-<arch>-v<version>.zip`.

#### Linux

```bash
# Debian/Ubuntu
sudo apt install qt6-base-dev qt6-tools-dev cmake g++

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
# headless: QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
./build/bin/I2PTorrents
```

Release / AppImage:

```bash
./build-linux.sh
```

Result: `dist/I2PTorrents/`, zip, AppImage, `.deb`, and `.rpm` when `dpkg-deb` / `rpmbuild` are available.

#### macOS

```bash
brew install qt@6 cmake
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
cmake --build build
ctest --test-dir build --output-on-failure
./build/bin/I2PTorrents
```

Release `.app`:

```bash
./build-macos.sh
```

Result: `dist/I2PTorrents.app` and `I2PTorrents-macOS-<arch>-v<version>.zip` (needs `macdeployqt` from Qt).

Version comes from the `VERSION` file.

### GitHub Releases (CI)

Tagged releases (`v*`, e.g. `v0.2.1`) and manual **Release** workflow runs build packages on GitHub Actions (no Docker):

| Platform | Artifacts |
| --- | --- |
| Windows x64 / ARM64 | `.zip` (windeployqt bundle) |
| Linux x86_64 / aarch64 | `.zip`, `.AppImage`, `.deb`, `.rpm` |
| macOS Intel / Apple Silicon | `.zip` (`.app` via macdeployqt) |

Push a version tag matching `VERSION`, or run **Actions → Release → Run workflow**. Assets are attached to the GitHub Release on tag pushes.

### First run

1. Start i2pd with a working `[MyTorrents]` section.
2. Open **Settings**. The i2pd directory and `tunnels.conf` are filled in after detection; change either path if the daemon lives somewhere else. Saving writes `rpcport`, `rpcpath`, `torrentsdir`, `rpcauth`, `rpcuser`, and `rpcpass` into that file. Restart i2pd afterwards. The file and its folder must be writable by the GUI user.
3. Offline fallback (RPC unavailable): the GUI may copy a `.torrent` into the saved folder path — that still needs write permission on `torrentsdir`.
4. **Create torrent** builds a BitTorrent v1 `.torrent` locally (SHA-1 pieces, like `transmission-create`). Default announce comes from `trackers=` in `tunnels.conf`. Optionally add the new file to i2pd via RPC. For seeding, keep the data under `torrentsdir` with matching paths.

### Features

- torrent list, progress, piece map, rates, peers, and info hash;
- file list on torrent click (available before the download finishes);
- simple card view in settings;
- copy info hash and open the download folder;
- add `.torrent` files or **magnet** links; **create** `.torrent` from a file or folder; **start/stop** a torrent; remove with or without data;
- search, filters, language (English / Русский), theme;
- automatic refresh and connection diagnostics;
- **Postman** catalog for [tracker2.postman.i2p](http://tracker2.postman.i2p/): search, categories, sort, paging, and **Add** (magnet, or a `.torrent` if the daemon rejects magnets);
- **Insula Occulta** catalog for [insulaocculta.i2p](http://insulaocculta.i2p/): search, categories, paging, and **Add**. The tracker itself is [tracker.insulaocculta.i2p](http://tracker.insulaocculta.i2p/) (announce `/a`, stats only);
- catalog proxy in Settings: **HTTP** (usually port 4444) or **SOCKS5** (usually port 4447).

### i2pd RPC limits

Current i2pd exposes `torrent-add`, `torrent-get`, `torrent-remove`, `torrent-start`, `torrent-stop`, and a limited `torrent-set`. On the openssl branch, `torrent-add` accepts `metainfo` (`.torrent`) and `filename` (magnet `xt=urn:btih:`). `torrent-get` returns `files`, `wanted`, `priorities`, `percentDone`, `eta`, `trackers`, `trackerStats`, `magnetLink` (name and tracker included, 1 Oct 2026), and peer `clientName`/`progress`/`flagStr` (origin: incoming, PEX, DHT). `wanted`/`priorities` are still stubs. `torrent-set` so far only adds a tracker to the tunnel (`trackerAdd`), not per-file skip or priority. Speed limits are not available. Magnets need i2pd openssl from 3 Sep 2026; `magnetLink` from 1 Oct 2026; start/stop from 29 Aug 2026.

### License

[BSD 3-Clause](LICENSE). Author: [Vade](AUTHORS).

---

<a id="ru"></a>

## Русский

<p align="right"><a href="#en">← English</a></p>

Кроссплатформенный настольный клиент для встроенного torrent-клиента i2pd на **C++17** и **Qt 6 Widgets**. Интерфейс в стиле [I2PChat-ng](https://github.com/MetanoicArmor/I2PChat-ng): светлая и ночная темы, карточки, компактная боковая панель.

### Загрузки и пакетные менеджеры

Сборки: [**Releases**](https://github.com/MetanoicArmor/i2ptorrents-gui/releases/latest) (Windows zip, Linux AppImage/`.deb`/`.rpm`, macOS `.app` zip). Шаблоны: [`packaging/`](packaging/).

| Платформа | Установка |
| --- | --- |
| **macOS** (Homebrew) | `brew install --cask metanoicarmor/i2ptorrents/i2ptorrents` |
| **Windows** (winget) | `winget install MetanoicArmor.I2PTorrents` *(после merge PR в winget-pkgs)* |
| **Arch** (AUR) | `yay -S i2ptorrents-bin` *(после публикации пакета в AUR)* |
| **Linux** (Flatpak) | Шаблон в [`packaging/flatpak/`](packaging/flatpak/) для Flathub |
| **Debian/Fedora** | `.deb` / `.rpm` на каждом релизе |

Нужен запущенный **i2pd** с туннелем `type=torrents` (см. ниже).

### Требования

- **i2pd** с torrent RPC (ветка openssl / сборка новее 2.61.0; Boost ≥ 1.81)
- **Qt 6** (Widgets + Network)
- **CMake** ≥ 3.16 и toolchain C++17 (MSVC, Clang или GCC)

### Установка i2pd и torrents-туннеля

1. Установите [i2pd](https://i2pd.website).
2. Добавьте секцию в `tunnels.conf`:

```ini
[MyTorrents]
type=torrents
trackers=http://tracker2.postman.i2p/announce.php,http://opentracker.dg2.i2p/a,http://opentracker.r4sas.i2p/announce,http://opentracker.simp.i2p/a,http://tracker.eeptorrent.i2p/a,http://opentracker.fattydove.i2p/a,http://opentracker-actix.i2p/announce,http://opentracker.bt.i2p/a,http://vern.i2p:6969/announce,http://atia.i2p/announce,http://sigmatracker.i2p/a,http://opentracker.skank.i2p/a,http://omitracker.i2p/announce,http://psa.i2p/a,http://tracker.nyaa2p.i2p/announce,udp://opentracker.dg2.i2p:6969,udp://tracker.insulaocculta.i2p:6969
torrentsdir=/path/to/torrents
rpcport=9191
rpcpath=mytorrents
rpcauth=true
rpcuser=i2ptorrents
rpcpass=change-me
dht=true
dhtfile=torrents.dht
```

Postman оставьте первым; остальные I2P opentracker помогают рою найти больше пиров. Создайте `torrentsdir` и дайте процессу i2pd право записи. Позже GUI может перезаписать из Настроек `rpcport`, `rpcpath`, `torrentsdir`, `trackers` и логин RPC.

**Где обычно лежит `tunnels.conf`**

| ОС | Пути (сначала тот, который можно записать) |
| --- | --- |
| Windows | `%APPDATA%\i2pd\tunnels.conf`, `%ProgramData%\i2pd\tunnels.conf` (служба) |
| macOS | `~/Library/Application Support/i2pd/tunnels.conf`, `~/.i2pd/tunnels.conf` |
| Linux | `~/.i2pd/tunnels.conf`, `/var/lib/i2pd/tunnels.conf` (служба), `/etc/i2pd/tunnels.conf`, `tunnels.d`, `tunnels.conf.d` |

3. Перезапустите i2pd.
4. Проверьте RPC:

```bash
curl -sS -X POST http://127.0.0.1:9191/mytorrents/rpc/ \
  -H 'Content-Type: application/json' \
  -d '{"method":"torrent-get","arguments":{"fields":["id","name"]},"tag":1}'
```

GUI превращает `http://127.0.0.1:9191/mytorrents` в `/mytorrents/rpc/`.
RPC остаётся на loopback. При `rpcauth=true` GUI шлёт HTTP Basic для этого туннеля.

#### Заметки для Linux (системный i2pd)

Сервис обычно работает от пользователя `i2pd`. Предпочтительно `torrentsdir=/home/i2pd/torrents`.

```bash
sudo mkdir -p /home/i2pd/torrents
sudo chown -R i2pd:i2pd /home/i2pd
```

При `ProtectHome=true` добавьте drop-in:

```bash
sudo mkdir -p /etc/systemd/system/i2pd.service.d
sudo tee /etc/systemd/system/i2pd.service.d/torrents.conf <<'EOF'
[Service]
ProtectHome=no
EOF
sudo systemctl daemon-reload
sudo systemctl restart i2pd
ss -tln | grep 9191
```

Для offline-fallback (RPC недоступен):

```bash
sudo usermod -aG i2pd "$USER"
sudo chmod 775 /home/i2pd/torrents
# перелогиньтесь
```

Если `9191` закрыт — смотрите `/var/lib/i2pd/i2pd.log`.

### Установка I2P Torrents GUI

Активный код — в `cpp/`, `native/`, `tests/`. Дерево Rust в `src/` CMake не собирает.

#### Windows

Нужны Visual Studio C++ Build Tools (MSVC) и Qt 6.

```powershell
.\scripts\setup-windows-dev.ps1 -InstallQt
# или: .\scripts\setup-windows-dev.ps1 -QtDir 'C:\Qt\6.8.3\msvc2022_64'

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
.\build\bin\Release\I2PTorrents.exe
```

Релиз:

```powershell
.\build-windows.ps1
```

Результат: `dist\I2PTorrents\I2PTorrents.exe` и zip.

#### Linux

```bash
sudo apt install qt6-base-dev qt6-tools-dev cmake g++

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/bin/I2PTorrents
```

Релиз / AppImage:

```bash
./build-linux.sh
```

#### macOS

```bash
brew install qt@6 cmake
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
cmake --build build
ctest --test-dir build --output-on-failure
./build/bin/I2PTorrents
```

Релиз `.app`:

```bash
./build-macos.sh
```

Версия берётся из файла `VERSION`.

### Релизы на GitHub (CI)

По тегу `v*` (например `v0.2.1`) и вручную через workflow **Release** собираются пакеты в GitHub Actions (без Docker):

| Платформа | Артефакты |
| --- | --- |
| Windows x64 / ARM64 | `.zip` |
| Linux x86_64 / aarch64 | `.zip`, `.AppImage`, `.deb`, `.rpm` |
| macOS Intel / Apple Silicon | `.zip` (`.app`) |

Создайте тег по версии из `VERSION` или запустите **Actions → Release → Run workflow**. На push тега файлы попадают в GitHub Release.

### Первый запуск

1. Запустите i2pd с рабочей секцией `[MyTorrents]`.
2. Откройте **Настройки**. Каталог i2pd и `tunnels.conf` подставляются после автодетекта; путь можно задать свой. Сохранение записывает в этот файл `rpcport`, `rpcpath`, `torrentsdir`, `rpcauth`, `rpcuser` и `rpcpass`. Затем перезапустите i2pd. У пользователя GUI должны быть права на запись файла и его каталога.
3. Offline-fallback: при недоступном RPC GUI может копировать `.torrent` в сохранённый путь — нужны права записи на `torrentsdir`.
4. **Создать торрент** собирает BitTorrent v1 `.torrent` локально (SHA-1 кусков, как `transmission-create`). Announce по умолчанию из `trackers=` в `tunnels.conf`. Можно сразу добавить файл в i2pd через RPC. Для раздачи данные должны быть в `torrentsdir` с теми же путями.

### Возможности

- список торрентов, прогресс, карта кусков, скорости, пиры и info hash;
- список файлов по клику на карточку;
- упрощённый вид карточек в настройках;
- копирование info hash и открытие папки загрузки;
- добавление `.torrent` или **магнит-ссылки**; **создание** `.torrent` из файла или папки; **старт/стоп** торрента; удаление с данными или без;
- поиск, фильтры, язык, тема;
- автообновление и диагностика соединения;
- каталог **Postman** для [tracker2.postman.i2p](http://tracker2.postman.i2p/): поиск, категории, сортировка, страницы и **Добавить** (магнит, либо `.torrent`, если демон не принимает магниты);
- каталог **Insula Occulta** для [insulaocculta.i2p](http://insulaocculta.i2p/): поиск, категории, страницы и **Добавить**. Сам трекер — [tracker.insulaocculta.i2p](http://tracker.insulaocculta.i2p/) (анонс `/a`, на сайте только статистика);
- прокси каталога в настройках: **HTTP** (обычно порт 4444) или **SOCKS5** (обычно порт 4447).

### Ограничения i2pd RPC

Доступны `torrent-add`, `torrent-get`, `torrent-remove`, `torrent-start`, `torrent-stop` и ограниченный `torrent-set`. В ветке openssl `torrent-add` принимает `metainfo` (`.torrent`) и `filename` (магнит `xt=urn:btih:`). `torrent-get` отдаёт `files`, `wanted`, `priorities`, `percentDone`, `eta`, `trackers`, `trackerStats`, `magnetLink` (имя и трекер, с 1 октября 2026), у пиров `clientName`/`progress`/`flagStr` (источник: входящий, PEX, DHT). `wanted`/`priorities` по-прежнему заглушки. `torrent-set` пока только добавляет трекер туннелю (`trackerAdd`), без пропуска и приоритета файлов. Лимиты скорости недоступны. Магниты — i2pd openssl от 3 сентября 2026, `magnetLink` — от 1 октября 2026, старт/стоп — от 29 августа 2026.

### Лицензия

[BSD 3-Clause](LICENSE). Автор: [Vade](AUTHORS).

---

## Support

<div align="center">

<img src="assets/btc_donation_qr.png" alt="Bitcoin donation QR" width="200">

```
bc1qfenneg8pt7g42f94uww3l3d7gtw6rl9dd3uslg
```

Minimum transaction: **0.0001 BTC**.  

Thank you / Спасибо 🙏

</div>
