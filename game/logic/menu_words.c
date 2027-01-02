/*
 * logic/menu_words.c - the words of the port's own menu pages, in three
 * languages.
 *
 * The game's pages have two kinds of text. Buttons have words in capitals, in
 * its system font, and those are English in the Japanese original as well. The
 * box at a page's head or foot says what the cursor is on: "name: value" in the
 * language of the player. Each patch drew its own pictures for those, each with
 * a typeface of its own (menu_faces.c has one like it for each).
 *
 * A row here is a word as the code has it, which is what an English button
 * says; how a box says it in English; the same in Japanese; and in Italian,
 * whose buttons have it in capitals, an accent as an apostrophe. What is not
 * here stays as it is: numbers, names, 480P. A language the port has no words
 * for gets the English ones.
 *
 * tools/menu_faces.py reads this file for the characters it has to draw: run it
 * after a change.
 */
#include "logic/port.h"
#include "logic/menu_words.h"

static const char *const k_words[][4] = {
    /* the pages */
    { "GRAPHICS", "Graphics", "グラフィック", "Grafica" },
    { "DETAILS", "Details", "詳細", "Dettagli" },
    { "SOUND", "Sound", "サウンド", "Audio" },
    { "CONTROL", "Control", "操作", "Comandi" },
    { "GAME", "Game", "ゲーム", "Gioco" },
    { "EXTRAS", "Extras", "その他", "Extra" },
    { "SAVE", "Save", "セーブ", "Salva" },
    /* the settings */
    { "FRAME RATE", "Frame rate", "フレームレート", "Fotogrammi" },
    { "SCREEN", "Screen", "画面", "Schermo" },
    { "HUD WIDTH", "HUD width", "HUDの幅", "Larghezza HUD" },
    { "HUD SIZE", "HUD size", "HUDのサイズ", "Dimensione HUD" },
    { "VIDEO OUTPUT", "Video output", "映像出力", "Uscita video" },
    { "SCANLINES", "Scanlines", "走査線", "Scanlines" },
    { "RESOLUTION", "Resolution", "解像度", "Risoluzione" },
    { "EDGE SMOOTHING", "Edge smoothing", "アンチエイリアス", "Antialiasing" },
    { "VIEW DISTANCE", "View distance", "描画距離", "Visibilità" },
    { "FAR DETAIL", "Far detail", "遠景の精細さ", "Dett. lontani" },
    { "TERRAIN EDGE", "Terrain edge", "地形の端", "Bordo terreno" },
    { "TERRAIN VARIETY", "Terrain variety", "地形の変化", "Varietà terreno" },
    { "GROUND DETAIL", "Ground detail", "地表の質感", "Dettagli suolo" },
    { "MODEL DETAIL", "Model detail", "モデルの精細さ", "Dettagli modelli" },
    { "FILTERING", "Filtering", "フィルタリング", "Filtro texture" },
    { "MIPMAPS", "Mipmaps", "ミップマップ", "Mipmap" },
    { "SMOOTH SKY", "Smooth sky", "滑らかな空", "Cielo sfumato" },
    { "DITHER", "Dither", "ディザ", "Dithering" },
    { "CLOUDS", "Clouds", "雲", "Nuvole" },
    { "VAPOUR", "Vapour", "水蒸気の雲", "Condensa" },
    { "BLOOM", "Bloom", "ブルーム", "Bloom" },
    { "LIGHT SHAFTS", "Light shafts", "光の筋", "Raggi di luce" },
    { "MOTION BLUR", "Motion blur", "モーションブラー", "Motion blur" },
    { "SOUNDTRACK", "Soundtrack", "サウンドトラック", "Colonna sonora" },
    { "MENU MUSIC", "Menu music", "メニューの曲", "Musica menu" },
    { "CONTROL TYPE", "Control type", "操作タイプ", "Tipo comandi" },
    { "HIGH-G TURN", "High-G turn", "ハイGターン", "Virata alto G" },
    { "SPECIAL WEAPONS", "Special weapons", "特殊兵装", "Armi speciali" },
    { "FLARES", "Flares (L3 + R3)", "フレア（L3+R3）", "Flare (L3 + R3)" },
    { "ENEMIES", "Enemies", "敵機", "Nemici" },
    { "WINGMEN PAGE", "Wingmen's page", "僚機の設定画面", "Pagina gregari" },
    { "MISSILE CAMERA", "Missile camera", "ミサイルカメラ", "Vista missile" },
    { "AUTOPILOT", "Autopilot", "オートパイロット", "Autopilota" },
    { "PRESSURE THROTTLE", "Pressure throttle", "感圧スロットル", "Gas a pressione" },
    { "STICK RESPONSE", "Stick response", "スティック特性", "Risposta stick" },
    { "STICK HANDLING", "Stick handling", "スティック操作", "Guida con stick" },
    { "VIBRATION", "Vibration", "振動", "Vibrazione" },
    { "FAST LOADING", "Fast loading", "高速ロード", "Caricamento rapido" },
    { "BUG FIXES", "Bug fixes", "バグ修正", "Correzioni bug" },
    { "LANGUAGE MENU", "Language menu", "言語メニュー", "Menu lingua" },
    /* their values */
    { "OFF", "off", "オフ", "no" },
    { "ON", "on", "オン", "sì" },
    { "ORIGINAL", "original", "オリジナル", "originale" },
    { "AGGRESSIVE", "aggressive", "攻撃的", "aggressivi" },
    { "ENHANCED", "enhanced", "強化", "migliorata" },
    { "CUSTOM", "custom", "カスタム", "su misura" },
    { "240 LINES", "240 lines", "240ライン", "240 linee" },
    { "480 LINES", "480 lines", "480ライン", "480 linee" },
    { "POP IN", "pop in", "ポップイン", "netto" },
    { "FADE", "fade", "フェード", "sfumato" },
    { "NORMAL", "normal", "標準", "normale" },
    { "EXTENDED", "extended", "拡張", "estesa" },
    { "FIXED", "fixed", "修正済み", "attive" },
    { "WIDER", "wider", "広め", "ampia" },
    { "MODERN ONLY", "Works with CONTROL on MODERN (KEY CONFIG)", "操作タイプ「MODERN」で使えます", "Solo con comandi MODERN" },
    { "FULL", "full", "最大", "piena" },
    { "SKY MIX", "Sky mix", "Sky mix", "Sky mix" },
    { "REMASTERED", "remastered", "リマスター", "remaster" },
    { "MODERN", "modern", "モダン", "moderno" },
    { "TYPE A", "type A", "タイプA", "tipo A" },
    { "TYPE B", "type B", "タイプB", "tipo B" },
    { "HIGH-G A", "Type A: accelerate + brake", "タイプA：加速+減速", "Tipo A: gas + freno" },
    { "HIGH-G B", "Type B: brake alone", "タイプB：減速のみ", "Tipo B: solo freno" },
    { "A ACCEL+BRAKE", "", "", "A gas+freno" },
    { "NEEDS MODERN", "", "", "solo MODERN" },
    { "B BRAKE", "", "", "B freno" },
    { "FLAT", "flat", "平面", "piatte" },
    { "VOLUMETRIC", "volumetric", "立体", "volumetriche" },
    { "LINEAR", "linear", "リニア", "lineare" },
    { "SMOOTH", "smooth", "スムーズ", "morbida" },
    { "PRECISE", "precise", "精密", "precisa" },
    { "LOW", "low", "低", "bassa" },
    { "HIGH", "high", "高", "alta" },
    { "SOFT", "soft", "弱め", "leggero" },
    { "STRONG", "strong", "強め", "forte" },
    { "MAXIMUM", "maximum", "最高", "massima" },
    { "PAGES", "pages", "ページ", "pagine" },
    { "HYBRID", "hybrid", "ハイブリッド", "ibrida" },
    { "COLOUR", "colour", "色", "colore" },
    { "TEXTURE TOO", "texture too", "模様も", "e texture" },
    /* SAVE */
    { "BACK", "Back", "戻る", "Indietro" },
    { "PILOT RECORDS TO A CARD", "Pilot records to a card", "パイロット記録をカードへ", "Dati pilota su card" },
    { "SAVED", "Options saved", "オプションを保存しました", "Opzioni salvate" },
    { "NOT SAVED", "Not saved", "保存できませんでした", "Opzioni non salvate" },
    { "OPTIONS SAVED", "Options saved", "", "Opzioni salvate" },
    { "THE OPTIONS COULD NOT BE SAVED", "Not saved", "", "Salvataggio non riuscito" },
    { "NO PILOT OR MISSION SLOT IS USED", "", "", "Nessuno slot pilota occupato" },
    { "NO ROOM, OR NOTHING TO WRITE TO", "", "", "Card assente o senza spazio" },
    /* KEY CONFIG with MODERN */
    { "MODERN BUTTONS", "Buttons as in the later games", "後のシリーズ作品と同じ配置", "Tasti come nei giochi successivi" },
    { "MODERN HIGH-G A", "L2 and R2: high-G turn", "L2+R2：ハイGターン", "L2 e R2: virata ad alto G" },
    { "MODERN HIGH-G B", "L2: high-G turn", "L2：ハイGターン", "L2: virata ad alto G" },
    { "MODERN AUTOPILOT", "L1 and R1: autopilot", "L1+R1：オートパイロット", "L1 e R1: autopilota" },
    { "MODERN WEAPON", "SELECT: change weapon", "SELECT：兵装の切り替え", "SELECT: cambia arma" },
    { "MODERN FLARES", "L3 and R3 together: flares", "L3+R3：フレア", "L3 e R3 insieme: flare" },
    { "MODERN VIEW", "R3: change view", "R3：視点の切り替え", "R3: cambia visuale" },
    { "MODERN LOOK", "Right stick: look around", "右スティック：見回す", "Stick destro: guardati attorno" },
    { "MODERN BACK", "L3 held: look back", "L3（長押し）：後方を見る", "L3 tenuto: guarda indietro" },
    { "MODERN WINGMEN", "D-pad: orders to wingmen", "方向キー：僚機への指示", "Croce: ordini ai gregari" },
    { "MODERN FOLLOW", "Missile held: follow it", "ミサイル長押し：追跡カメラ", "Missile tenuto: seguilo" },
    { "MODERN TARGET", "Next target held: look at it", "ターゲット長押し：目標を注視", "Bersaglio tenuto: guardalo" },
    { "MODERN MAP", "Radar zoom pressed hard: map", "レーダーズーム強押し：マップ", "Radar premuto a fondo: mappa" },
    /* the Mission Simulator */
    { "FREE FLIGHT", "Free Flight", "フリーフライト", "Volo Libero" },
    { "WHERE TO FLY", "Where to fly", "飛行エリアの選択", "Dove volare" },
    { "WHAT TO FLY", "What to fly", "使用機体の選択", "Cosa pilotare" },
    { "WHAT TO HEAR", "What to hear", "BGMの選択", "Cosa ascoltare" },
    { "SQUARE PLAYS", "What to hear (Square: play)", "□：試聴", "Quadrato: ascolta" },
    { "SQUARE STOPS", "Square: stop", "□：停止", "Quadrato: ferma" },
    { "TAKE OFF", "Take off", "出撃", "In volo" },
    { "BOOSTER", "Rocket booster", "ロケットブースター", "Razzo vettore" },
    { "TRANSPORT", "Transport", "輸送機", "Trasporto" },
    { "BOMBER", "Bomber", "爆撃機", "Bombardiere" },
    { "HELICOPTER", "Helicopter", "ヘリコプター", "Elicottero" },
    { "TILTROTOR", "Tiltrotor", "ティルトローター", "Convertiplano" },
    { "TANKER", "Tanker", "空中給油機", "Aerocisterna" },
    { "AIRLINER", "Airliner", "旅客機", "Aereo di linea" },
    { "SPACEPLANE", "Spaceplane", "宇宙往還機", "Spazioplano" },
    { "TLS", "Tactical Laser System", "戦術レーザーシステム", "Sistema laser tattico" },
    { "MAP", "", "", "Mappa" },
    { "AIRCRAFT", "", "", "Aereo" },
    { "MUSIC", "", "", "Musica" },
    { "START", "", "", "Decolla" },
    { "OF THE MISSION", "Of the mission", "", "Della missione" },
    { "UNUSED", "Unused", "", "Inutilizzate" },
    { "OUROBOROS FROM GR", "", "", "Ouroboros da GR" },
    { "OUROBOROS FROM NEUCOM", "", "", "Ouroboros da Neucom" },
    /* the options' EXTRA and its Movie Player (the AppenDisc's titles) */
    { "EXTRA", "", "", "" },
    { "MOVIE OPENING", "Opening movie", "オープニングムービー", "Filmato d'apertura" },
    { "MOVIE WORLD TOPICS", "World Topics", "ワールドトピックス", "World Topics" },
    { "MOVIE UPEO JET", "UPEO jet shot down", "UPEO専用機撃墜", "Abbattuto il jet UPEO" },
    { "MOVIE NANOBYTES", "Nanobytes", "ナノバイト", "Nanobyte" },
    { "MOVIE MEMORIES 1", "Memories 1", "追憶 1", "Ricordi 1" },
    { "MOVIE REUNION", "Reunion", "再会", "Incontro" },
    { "MOVIE NIGHT SKY", "Under the night sky", "夜空の下で", "Sotto il cielo notturno" },
    { "MOVIE UPEO JET 2", "UPEO jet: the crash", "UPEO専用機：墜落", "Jet UPEO: lo schianto" },
    { "MOVIE MEGAFLOAT", "The Megafloat sinks", "メガフロート撃沈", "Affonda la Megafloat" },
    { "MOVIE MEMORIES 2", "Memories 2", "追憶 2", "Ricordi 2" },
    { "MOVIE MEMORIES 3", "Memories 3", "追憶 3", "Ricordi 3" },
    { "MOVIE OPPOSING VIEWS", "Opposing views", "対立する想い", "Idee opposte" },
    { "MOVIE IDEAL AND REALITY", "Ideal and reality", "理想と現実", "Ideale e realtà" },
    { "MOVIE SIMON", "What moves Simon", "サイモンの心境", "L'animo di Simon" },
    { "MOVIE SURVIVOR", "The survivor", "生存者", "Il superstite" },
    { "MOVIE RENDEZVOUS", "Rendezvous", "ランデブー", "Rendezvous" },
    { "MOVIE LABORATORY", "At the laboratory", "研究所にて", "Al laboratorio" },
    { "MOVIE NOT FOUND", "No body found", "遺体発見されず", "Nessun corpo trovato" },
    { "MOVIE X-49", "Meet the X-49", "X-49スクープ映像", "Ecco l'X-49" },
    { "MOVIE STAFF", "Staff roll", "スタッフロール", "Titoli di coda" },
    { "ROUTES", "", "", "Percorsi" },
    { "ROUTE MAP", "", "", "Percorsi" },
    { "ENDING", "Ending", "エンディング", "Finale" },
    { "HOW DEFECT 3", "Go with Dision after mission 03", "03：ディジョンの誘いに乗る", "Segui Dision dopo la missione 03" },
    { "HOW NTGT", "06: destroy every NTGT", "06：NTGTを全て破壊", "06: distruggi tutti gli NTGT" },
    { "HOW SPEEDBOAT", "20: destroy the speedboat", "20：逃走する高速艇を破壊", "20: distruggi il motoscafo" },
    { "HOW WINGMAN", "24: help your wingman", "24：僚機を援護", "24: aiuta il gregario" },
    { "HOW STAY", "Stay where you are", "残留を選ぶ", "Resta dove sei" },
    { "HOW DAMAGE", "Do enough damage in the one before", "前の任務で十分な損害を与える", "Fai abbastanza danni in quella prima" },
    { "HOW HELICOPTER", "28: change sides, or 29: let the helicopter go", "28：離反、または29：ヘリを逃がす", "28: cambia parte, o 29: lascia andare l'elicottero" },
    { "HOW DISOBEY", "09: disobey the order", "09：命令に背く", "09: disobbedisci all'ordine" },
    { "HOW FOLLOW", "39: follow the order", "39：命令に従う", "39: segui l'ordine" },
    { "HOW DEFECT 43", "43: change sides", "43：離反", "43: cambia parte" },
    /* the wingmen's orders */
    { "ORDERS", "", "", "Ordini" },
    { "ALL WINGMEN", "", "", "Tutti i gregari" },
    { "AS BRIEFED", "", "", "Come da piano" },
    { "ATTACK", "", "", "Attacca" },
    { "COVER", "", "", "Copertura" },
    { "DISPERSE", "", "", "Dispersione" },
    { "DISPERSE AIR", "", "", "Solo aria" },
    { "DISPERSE GROUND", "", "", "Solo terra" },
    { "SP WEAPON", "", "", "Arma spec" },
    { "FORM UP", "", "", "Formazione" },
    { "WEAPON", "", "", "Arma" },
    { "TWO MISSILES", "", "", "Due missili" },
    { "HOMING LASER", "", "", "Laser guidato" },
    { "SHORT RANGE", "", "", "Corto raggio" },
    { "GROUND MISSILE", "", "", "Missile terra" },
    { "SPREAD BOMB", "", "", "Bomba spread" },
    /* their page in the hangar */
    { "WINGMAN", "", "", "Gregario" },
    { "WINGMAN KEYS", "O: next   X: back   START: mission", "○:次へ  ×:戻る  START:出撃", "O: avanti   X: indietro   START: missione" },
    /* the pause menu's pages and the replay's */
    { "OPTIONS", "Options", "", "Opzioni" },
    { "PHOTO MODE", "", "", "Foto" },
    { "ZOOM", "", "", "Zoom" },
    { "LOOK", "", "", "Stile" },
    { "BRIGHTNESS", "", "", "Luminosità" },
    { "CONTRAST", "", "", "Contrasto" },
    { "RED", "", "", "Rosso" },
    { "GREEN", "", "", "Verde" },
    { "BLUE", "", "", "Blu" },
    { "VIGNETTE", "", "", "Vignettatura" },
    { "PLAIN", "", "", "Neutro" },
    { "WARM", "", "", "Caldo" },
    { "COLD", "", "", "Freddo" },
    { "DUSK", "", "", "Tramonto" },
    { "FADED", "", "", "Sbiadito" },
    { "AMBER", "", "", "Ambra" },
    { "NIGHT VISION", "", "", "Notturno" },
    { "HEAVY", "", "", "Pesante" },
    { "PHOTO%03d.JPG SAVED", "", "", "PHOTO%03d.JPG salvata" },
    { "PHOTO%03d.JPG ON USB", "", "", "PHOTO%03d.JPG su USB" },
    { "PHOTO%03d.JPG ON THE CARD", "", "", "PHOTO%03d.JPG su card" },
    { "NO ROOM TO SAVE A PHOTO", "", "", "Spazio insufficiente" },
    { "O PHOTO   X BACK", "", "", "O foto   X indietro" },
    /* two players: the simulator's page, and the HUD's lines */
    { "VERSUS", "Versus", "対戦", "Versus" },
    { "MODE", "", "", "Modo" },
    { "TIME", "", "", "Tempo" },
    { "SCORE BY", "", "", "Conta" },
    { "FIRST TO", "", "", "Primo a" },
    { "MOST KILLS", "", "", "Più abbattuti" },
    { "ONE ON ONE", "", "", "Uno contro uno" },
    { "POINTS", "", "", "Punti" },
    { "KILLS", "", "", "Abbattuti" },
    { "KILL", "", "", "Abbattuto" },
    { "CHOOSE A MODE", "Choose a mode", "モードの選択", "Scegli il modo" },
    { "CHOOSE A PLACE", "Choose a place", "場所の選択", "Scegli il luogo" },
    { "THE FIRST PLAYER'S AIRCRAFT", "Player 1's aircraft", "1Pの機体", "Aereo del giocatore 1" },
    { "THE SECOND PLAYER'S AIRCRAFT", "Player 2's aircraft", "2Pの機体", "Aereo del giocatore 2" },
    { "TIME LIMIT", "Time limit", "制限時間", "Limite di tempo" },
    { "HOW TO WIN", "How to win", "勝利条件", "Come si vince" },
    { "HOW GOOD THE ENEMIES ARE", "How good the enemies are", "敵の強さ", "Bravura dei nemici" },
    { "BEGIN", "Begin", "開始", "Inizia" },
    { "A DRAW", "", "", "Pareggio" },
    { "WINS", "", "", "vince" },
    { "SHOT DOWN", "Shot down", "撃墜", "Abbattuto" },
    { "PLAYER 2", "Player 2", "プレイヤー2", "Giocatore 2" },
    /* named enemies */
    { "ACE", "", "", "Asso" },
    { "O ACES", "", "", "O assi" },
    { "ACES", "Aces", "エース", "Assi" },
    { "GUESTS", "Guests", "ゲスト", "Ospiti" },
    { "RECORDS", "Records", "記録", "Dati" },
    { "STILL FLYING", "", "", "Ancora in volo" },
    { "ON NORMAL, HARD OR VERY HARD", "", "", "A livello normale o superiore" },
    { "HIS AIRCRAFT IS IN YOUR HANGAR", "", "", "Il suo aereo ti aspetta in hangar" },
    { "ON HARD OR VERY HARD, ONCE", "", "", "A livello difficile, dopo" },
    { "HAS BEEN SHOT DOWN", "", "", "abbattuto" },
    { "SHOOT DOWN %u ENEMIES WITHIN %u SECONDS", "", "", "Abbatti %u nemici in %u secondi" },
    { "DESTROY A TARGET IN THE FIRST %u SECONDS", "", "", "Distruggi un bersaglio nei primi %u secondi" },
    { "SHOOT DOWN %u ENEMIES WITHOUT BEING HIT", "", "", "Abbatti %u nemici senza essere colpito" },
    { "DESTROY %u ENEMIES THAT ARE NOT TARGETS", "", "", "Distruggi %u nemici che non sono bersagli" },
    { "SHOOT DOWN AN ENEMY WITH THE GUN", "", "", "Abbatti un nemico con il cannone" },
    { "SHOOT DOWN %u ENEMIES WITH THE GUN", "", "", "Abbatti %u nemici con il cannone" },
    { "DESTROY %u ENEMIES WITH %u MISSILES AT MOST", "", "", "Distruggi %u nemici con al massimo %u missili" },
    { "FLY BELOW 500 FT FOR %u SECONDS IN ALL", "", "", "Vola sotto i 500 piedi per %u secondi in tutto" },
    { "CLIMB ABOVE %u000 FT", "", "", "Sali oltre i %u000 piedi" },
    { "LET A WINGMAN SHOOT DOWN AN ENEMY", "", "", "Fai abbattere un nemico da un gregario" },
    /* the Mission Builder: its page, then the editor */
    { "MISSION BUILDER", "Mission Builder", "ミッションビルダー", "Editor Missioni" },
    { "WHAT TO BUILD ON", "What to build on", "土台の選択", "Da dove iniziare" },
    { "WHOSE SKY AND TILES", "Whose sky and tiles", "空とタイルの選択", "Cielo e terreno" },
    { "BUILD", "Build", "作成開始", "Costruisci" },
    { "FLY THIS MAP", "Fly this map", "このマップを飛行", "Vola su questa mappa" },
    { "GO ON BUILDING", "Go on building", "作成を続ける", "Continua a costruire" },
    { "PLACE", "", "", "Luogo" },
    { "THE OPEN SEA", "", "", "Mare aperto" },
    { "NOTHING ON IT YET", "", "", "Ancora vuoto" },
    { "A MAP OF THE GAME", "", "", "Una mappa del gioco" },
    { "AS IT IS", "", "", "Tale e quale" },
    { "SAVED HERE", "", "", "Salvata qui" },
    { "ON USB", "", "", "Su USB" },
    { "ON CARD 1", "", "", "Sulla card 1" },
    { "ON CARD 2", "", "", "Sulla card 2" },
    { "NOT SAVED YET", "Not saved yet", "未保存", "Non ancora salvata" },
    { "NO TILES.BIN: BUILD AGAIN", "", "", "Manca TILES.BIN" },
    { "NOT ENOUGH MEMORY", "", "", "Memoria esaurita" },
    { "EIGHT TILE SETS ARE THE MOST", "", "", "Massimo otto terreni" },
    { "NO ROOM FOR MORE TILES", "", "", "Troppi tasselli" },
    { "TILES.BIN CANNOT BE READ", "", "", "TILES.BIN illeggibile" },
    { "THE MAP CANNOT BE READ", "", "", "Mappa illeggibile" },
    { "ITS TILES ARE NOT IN TILES.BIN", "", "", "Tasselli mancanti" },
    { "TEST FLIGHT", "", "", "Volo di prova" },
    { "SAVE AS A NEW MAP", "", "", "Salva come nuova" },
    { "ADD TILES OF", "", "", "Aggiungi" },
    { "TILES IN USE", "", "", "Tasselli" },
    { "OPEN SEA IN HAND", "", "", "Prendi il mare" },
    { "LEAVE THE BUILDER", "", "", "Esci" },
    { "NEW", "", "", "Nuova" },
    { "SURE?", "", "", "Sicuro?" },
    { "UNSAVED", "", "", "Non salvata" },
    { "MAP%03d SAVED", "", "", "MAP%03d salvata" },
    { "MAP%03d ON USB", "", "", "MAP%03d su USB" },
    { "MAP%03d ON THE CARD", "", "", "MAP%03d sulla card" },
    { "MAP%03d ON CARD 2", "", "", "MAP%03d sulla card 2" },
    { "NO ROOM TO SAVE THE MAP", "", "", "Spazio insufficiente" },
    { "NOTHING TO UNDO", "", "", "Niente da annullare" },
    { "THE MAP OF", "", "", "Mappa:" },
    { "ALL TILES OF", "", "", "Tasselli:" },
    { "IN HAND", "", "", "In mano:" },
    { "OPEN SEA", "", "", "Mare" },
    { "O TAKE   X BACK   L1 R1 ANOTHER", "", "", "O prendi  X indietro  L1 R1 altra" },
    { "O PUT  X UNDO  TRIANGLE GAME MAPS", "", "", "O posa  X annulla  triangolo: mappe" },
    { "START MENU   SELECT SIZE", "", "", "START menu   SELECT misura" },
    { "SPEED", "", "", "Velocità" },
    { "CAMERA", "", "", "Visuale" },
    { "WATCH", "", "", "Segui" },
    { "TEXT", "", "", "Testo" },
    { "FROM THE START", "", "", "Dall'inizio" },
    { "SELECT  SPEED AND CAMERA", "", "", "SELECT  velocità e visuale" },
    { "PAUSE", "", "", "Pausa" },
    { "BEHIND", "", "", "Dietro" },
    { "SIDE", "", "", "Lato" },
    { "NOSE", "", "", "Muso" },
    { "COCKPIT", "", "", "Abitacolo" },
    { "ORBIT", "", "", "Orbita" },
    { "PLAYER", "", "", "Giocatore" },
    { "TARGET", "", "", "Bersaglio" },
    /* a map's own task (own_mission.c) */
    { "MISSION ACCOMPLISHED", "", "", "Missione compiuta" },
    { "MISSION FAILED", "", "", "Missione fallita" },
    { "TARGETS", "", "", "Bersagli" },
    { "DEFEND", "", "", "Difendi" },
    { "TO GO", "", "", "Mancano" },
};
enum { ENGLISH = 1, JAPANESE, ITALIAN };

__attribute__((weak)) const char *platform_language_id(int i) { (void)i; return "JP"; }
static const char *language(void) { const char *id = platform_language_id(g_setting[SET_LANGUAGE]); return id ? id : "JP"; }
int menu_tongue(void)
{
    const char *const id = language();
    return !strcmp(id, "JP") ? TONGUE_JAPANESE : !strncmp(id, "ITA", 3) ? TONGUE_ITALIAN : TONGUE_ENGLISH;
}
int menu_nemo(void) { return !strcmp(language(), "ENG_NEMO"); }
int menu_english_art(void) { return menu_tongue() != TONGUE_ITALIAN; }

static const char *found(const char *english, u32 which)
{
    for (u32 k = 0; k < AC3_COUNT(k_words); ++k)
        if (!strcmp(k_words[k][0], english)) return *k_words[k][which] ? k_words[k][which] : NULL;
    return NULL;
}
const char *menu_say(const char *english)
{
    const int t = menu_tongue();
    const char *const word = found(english, t == TONGUE_JAPANESE ? JAPANESE : t == TONGUE_ITALIAN ? ITALIAN : ENGLISH);
    return word ? word : english;
}
static const char *capitals(const char *english, bool apostrophes)
{
    /* (a few can be asked for before one of them is drawn) */
    static char text[12][64];
    static u32 turn;
    const char *from = menu_tongue() == TONGUE_ITALIAN ? found(english, ITALIAN) : NULL;
    if (!from) return english;
    char *const to = text[turn++ % 12];
    u32 n = 0;
    for (bool form = false; *from && n < sizeof text[0] - 2; ++from) {
        const u8 c = (u8)*from;
        if (c == 0xC3) {                /* an accented vowel: its letter, and an apostrophe */
            static const struct { u8 code; char letter; } k_accent[] = { { 0xA0, 'A' }, { 0xA8, 'E' }, { 0xA9, 'E' }, { 0xAC, 'I' }, { 0xB2, 'O' }, { 0xB9, 'U' } };
            const u8 code = (u8)*++from;
            for (u32 k = 0; k < AC3_COUNT(k_accent); ++k) if (k_accent[k].code == code) { to[n++] = k_accent[k].letter; if (apostrophes) to[n++] = '\''; }
            continue;
        }
        if (c == '%') form = true;      /* ("%03d" stays) */
        to[n++] = !form && c >= 'a' && c <= 'z' ? (char)(c - 32) : (char)c;
        if (c == 'd' || c == 'u') form = false;
    }
    to[n] = 0;
    return to;
}
const char *menu_word(const char *english) { return capitals(english, true); }
const char *menu_hud_word(const char *english) { return capitals(english, false); }

/* "Name: value", as each language's own pictures have it */
const char *menu_pair(const char *name, const char *value)
{
    static char text[96];
    static const char *const k_form[] = { [TONGUE_ENGLISH] = "%s: %s", [TONGUE_JAPANESE] = "%s：%s", [TONGUE_ITALIAN] = "%s : %s" };
    char first[48];
    snprintf(first, sizeof first, "%s", menu_say(value));
    if (menu_tongue() == TONGUE_ENGLISH && first[0] >= 'a' && first[0] <= 'z') first[0] = (char)(first[0] - 32);
    snprintf(text, sizeof text, k_form[menu_tongue()], menu_say(name), first);
    return text;
}
