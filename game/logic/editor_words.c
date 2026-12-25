/*
 * logic/editor_words.c - what the Mission Builder's editor says, in English,
 * Japanese and Italian (editor_kit.h, ew). The letters it needs are drawn by
 * tools/editor_letters.py, which reads this file: to be run again after a
 * change to a Japanese word.
 */
#include "logic/editor_kit.h"
#include "logic/menu_words.h"
#include "logic/port.h"

static const struct { const char *en, *ja, *it; } k_words[] = {
    /* the first screen (start_screen.c) */
    { "LANGUAGE", "言語", "LINGUA" }, { "SCREEN", "画面", "SCHERMO" }, { "START THE GAME", "ゲーム開始", "AVVIA IL GIOCO" }, { "THE ORIGINAL", "オリジナル", "L'ORIGINALE" },
    { "PICK THE SHAPE THAT SHOWS A ROUND DISC.", "円が丸く見える方を選んでください。", "SCEGLI IL FORMATO CON IL DISCO ROTONDO." },
    /* tabs and lists */
    { "LAND", "地形", "TERRENO" }, { "UNITS", "ユニット", "UNITÀ" }, { "TASK", "任務", "OBIETTIVO" }, { "SKY", "空と天候", "CIELO" }, { "RANDOM MAP", "自動生成", "MAPPA CASUALE" },
    { "FILE", "ファイル", "FILE" }, { "GROUND BRUSHES", "地形ブラシ", "PENNELLI" }, { "STRUCTURES", "建造物", "STRUTTURE" }, { "ADD A PLACE", "場所を追加", "AGGIUNGI LUOGO" },
    { "ON THIS MAP", "このマップ上", "SULLA MAPPA" }, { "ALL PLACES OF THIS MAP", "このマップの全ての場所", "TUTTI I LUOGHI DELLA MAPPA" }, { "IN USE", "使用中", "IN USO" },
    { "PLACES", "場所", "LUOGHI" }, { "TILES", "タイル", "TASSELLI" }, { "SETTINGS", "設定", "OPZIONI" },
    /* what the ground is */
    { "SEA", "海", "MARE" }, { "SHALLOWS", "浅瀬", "BASSIFONDI" }, { "COAST", "海岸", "COSTA" }, { "PLAINS", "平原", "PIANURA" }, { "FOREST", "森林", "FORESTA" }, { "HILLS", "丘陵", "COLLINE" },
    { "MOUNTAINS", "山岳", "MONTAGNE" }, { "RIVERS", "河川", "FIUMI" }, { "DESERT", "砂漠", "DESERTO" }, { "SNOW AND ICE", "雪と氷", "NEVE E GHIACCIO" }, { "CITY", "市街地", "CITTÀ" },
    { "HIGH-RISES", "高層ビル", "GRATTACIELI" }, { "INDUSTRY", "工業地帯", "INDUSTRIA" }, { "HARBOUR", "港湾", "PORTO" }, { "AIRFIELD", "飛行場", "AEROPORTO" },
    { "ROADS AND BRIDGES", "道路と橋", "STRADE E PONTI" }, { "FACILITIES", "施設", "IMPIANTI" }, { "UNDERGROUND", "地下", "SOTTOSUOLO" }, { "PIECE OF THE MAP", "マップの一部", "PEZZO DI MAPPA" },
    /* places */
    { "EXPO CITY", "エキスポシティ", "EXPO CITY" }, { "WAIAPOLO MOUNTAINS", "ワイアポロ山脈", "MONTI WAIAPOLO" }, { "CHOPINBURG", "ショパンブルグ", "CHOPINBURG" }, { "ROCKY ISLAND", "ロッキー島", "ISOLA ROCKY" },
    { "HATTIES RAVINE", "ハティーズ渓谷", "GOLA DI HATTIES" }, { "AXEL BAY", "アクセル湾", "BAIA AXEL" }, { "LAMBERT MOUNTAINS", "ランバート山脈", "MONTI LAMBERT" }, { "WHITE VALLEY", "ホワイトバレー", "WHITE VALLEY" },
    { "COMONA ISLANDS", "コモナ諸島", "ISOLE COMONA" }, { "SANDBURY DESERT", "サンドベリー砂漠", "DESERTO SANDBURY" }, { "PORT EDWARDS", "ポートエドワーズ", "PORT EDWARDS" }, { "NORTH POINT", "ノースポイント", "NORTH POINT" },
    { "SCOFIELD PLATEAU", "スコフィールド高原", "ALTOPIANO SCOFIELD" }, { "AMBER MOUNTAINS", "アンバー山脈", "MONTI AMBER" }, { "PETROL COAST", "ペトロルコースト", "COSTA PETROL" }, { "EUSIAN OCEAN", "ユージア洋", "OCEANO EUSIANO" },
    { "GEOFRONT", "ジオフロント", "GEOFRONTE" }, { "GULF OF ST. ARK", "セントアーク湾", "GOLFO DI ST. ARK" }, { "UNKNOWN", "不明", "SCONOSCIUTO" },
    { "NIGHT", "夜", "NOTTE" }, { "DUSK", "薄暮", "CREPUSCOLO" }, { "DAY", "昼", "GIORNO" },
    /* units */
    { "FIGHTERS", "戦闘機", "CACCIA" }, { "ATTACKERS", "攻撃機", "ATTACCO AL SUOLO" }, { "LARGE AIRCRAFT", "大型機", "VELIVOLI GRANDI" }, { "HELICOPTERS", "ヘリコプター", "ELICOTTERI" }, { "AIR DEFENCE", "防空", "DIFESA AEREA" },
    { "SHIPS", "艦船", "NAVI" }, { "BUILDINGS", "建物", "EDIFICI" }, { "TANKER", "空中給油機", "AEROCISTERNA" }, { "BOMBER", "爆撃機", "BOMBARDIERE" }, { "AIRSHIP", "飛行船", "DIRIGIBILE" }, { "CRUISE MISSILE", "巡航ミサイル", "MISSILE DA CROCIERA" },
    { "ROCKET", "ロケット", "RAZZO" }, { "DRONE", "無人機", "DRONE" }, { "TILTROTOR", "ティルトローター機", "CONVERTIPLANO" }, { "HELICOPTER", "ヘリコプター", "ELICOTTERO" }, { "SATELLITE", "衛星", "SATELLITE" }, { "BALLOON", "気球", "PALLONE" },
    { "AA GUN", "対空砲", "CANNONE AA" }, { "SAM", "地対空ミサイル", "SAM" }, { "SAM TURRET", "ミサイル砲塔", "TORRETTA SAM" }, { "TANK", "戦車", "CARRO ARMATO" }, { "RADAR", "レーダー", "RADAR" }, { "ANTENNA", "アンテナ", "ANTENNA" },
    { "PATROL BOAT", "哨戒艇", "MOTOVEDETTA" }, { "CARRIER", "空母", "PORTAEREI" }, { "DESTROYER", "駆逐艦", "CACCIATORPEDINIERE" }, { "SUBMARINE", "潜水艦", "SOTTOMARINO" }, { "CRUISER", "巡洋艦", "INCROCIATORE" }, { "FRIGATE", "フリゲート", "FREGATA" },
    { "TRANSPORT SHIP", "輸送船", "NAVE DA TRASPORTO" }, { "CONTAINER", "コンテナ", "CONTAINER" }, { "CONTROL TOWER", "管制塔", "TORRE DI CONTROLLO" }, { "TOWER", "タワー", "TORRE" }, { "DOME", "ドーム", "CUPOLA" }, { "FUEL TANK", "燃料タンク", "SERBATOIO" }, { "FACTORY", "工場", "FABBRICA" },
    { "BUNKER", "掩体壕", "BUNKER" }, { "BRIDGE", "橋", "PONTE" }, { "WALL", "防壁", "MURO" },
    { "ALLY", "味方", "ALLEATO" }, { "ENEMY", "敵", "NEMICO" }, { "NEUTRAL", "中立", "NEUTRALE" }, { "PATROL", "哨戒", "PATTUGLIA" }, { "ATTACK", "攻撃", "ATTACCA" }, { "ESCORT", "護衛", "SCORTA" }, { "HOLD", "待機", "RESTA" },
    { "WEAK", "弱い", "DEBOLE" }, { "NORMAL", "普通", "NORMALE" }, { "STRONG", "強い", "FORTE" }, { "ACE", "エース", "ASSO" }, { "SIDE", "陣営", "SCHIERAMENTO" }, { "ORDER", "命令", "ORDINE" }, { "STRENGTH", "耐久力", "RESISTENZA" },
    { "ALTITUDE", "高度", "QUOTA" }, { "ON THE GROUND", "地上", "A TERRA" }, { "HEADING", "方位", "DIREZIONE" }, { "WAVE", "出現", "ONDATA" }, { "TARGET (TGT)", "目標 (TGT)", "BERSAGLIO (TGT)" }, { "YES", "はい", "SÌ" }, { "NO", "いいえ", "NO" },
    { "TAKE IT AWAY", "取り除く", "TOGLI" }, { "DONE", "決定", "FATTO" }, { "FROM THE START", "最初から", "DALL'INIZIO" }, { "SECOND", "第2波", "SECONDA" }, { "THIRD", "第3波", "TERZA" }, { "FOURTH", "第4波", "QUARTA" }, { "FIFTH", "第5波", "QUINTA" },
    { "SIXTH", "第6波", "SESTA" }, { "NO UNIT HERE", "ここにユニットはありません", "NESSUNA UNITÀ QUI" },
    /* the task */
    { "FREE FLIGHT", "自由飛行", "VOLO LIBERO" }, { "DESTROY ALL ENEMIES", "敵の全滅", "DISTRUGGI TUTTI I NEMICI" }, { "DESTROY THE TARGETS", "目標の破壊", "DISTRUGGI I BERSAGLI" }, { "DEFEND THE TARGETS", "目標の防衛", "DIFENDI I BERSAGLI" },
    { "SURVIVE", "生き残る", "SOPRAVVIVI" }, { "REACH THE PLACE", "目的地に到達", "RAGGIUNGI IL LUOGO" }, { "NOBODY SAYS WHEN IT IS OVER.", "終わりはありません。", "NESSUNO DICE QUANDO È FINITA." }, { "EVERY ENEMY OF EVERY WAVE.", "全ての波の敵を倒します。", "OGNI NEMICO DI OGNI ONDATA." },
    { "ONLY THE ENEMIES MARKED TGT.", "TGTの付いた敵だけです。", "SOLO I NEMICI SEGNATI TGT." }, { "NO ALLY MARKED TGT MAY BE LOST UNTIL THE TIME IS UP.", "時間までTGTの付いた味方を守ります。", "NESSUN ALLEATO TGT VA PERSO FINO ALLO SCADERE DEL TEMPO." },
    { "STAY IN THE AIR UNTIL THE TIME IS UP.", "時間まで飛び続けます。", "RESTA IN VOLO FINO ALLO SCADERE DEL TEMPO." }, { "BE AT THE MARKED PLACE IN TIME.", "時間内に目的地へ向かいます。", "RAGGIUNGI IN TEMPO IL LUOGO SEGNATO." },
    { "FOR HOW LONG", "継続時間", "PER QUANTO" }, { "TIME LIMIT", "制限時間", "TEMPO LIMITE" }, { "NONE", "なし", "NESSUNO" }, { "THE PLACE IS HERE", "ここを目的地にする", "IL LUOGO È QUI" }, { "THE PLAYER STARTS HERE", "ここから開始", "IL GIOCATORE PARTE QUI" }, { "START ALTITUDE", "開始高度", "QUOTA DI PARTENZA" }, { "PLAYER", "プレイヤー", "GIOCATORE" }, { "HOW NEAR", "到達範囲", "DISTANZA" },
    /* the sky */
    { "TIME OF DAY", "時間帯", "ORA DEL GIORNO" }, { "WEATHER", "天候", "METEO" }, { "AS THE PLACE HAS IT", "場所のまま", "COME NEL LUOGO" }, { "DAWN", "夜明け", "ALBA" }, { "MORNING", "朝", "MATTINA" }, { "NOON", "正午", "MEZZOGIORNO" },
    { "AFTERNOON", "午後", "POMERIGGIO" }, { "SUNSET", "夕焼け", "TRAMONTO" }, { "EVENING", "夕方", "SERA" }, { "DEEP NIGHT", "深夜", "NOTTE FONDA" }, { "OVERCAST", "曇天", "COPERTO" }, { "THUNDERSTORM", "雷雲", "TEMPORALE" }, { "POLAR DAY", "極地の昼", "GIORNO POLARE" },
    { "CLEAR", "晴れ", "SERENO" }, { "RAIN", "雨", "PIOGGIA" }, { "SNOW", "雪", "NEVE" }, { "MIST", "霧", "NEBBIA" }, { "CLOUDS", "雲", "NUVOLE" }, { "ON", "オン", "SÌ" }, { "OFF", "オフ", "NO" },
    { "ANY LIGHT AND WEATHER OF THE GAME OVER ANY LAND.", "どの土地にもゲーム中の光と天候を使えます。", "OGNI LUCE E TEMPO DEL GIOCO SU OGNI TERRENO." },
    /* random maps */
    { "KIND OF LAND", "地形の種類", "TIPO DI TERRENO" }, { "ISLANDS", "諸島", "ISOLE" }, { "GREEN ISLANDS", "緑の諸島", "ISOLE VERDI" }, { "OCEAN BASES", "洋上基地", "BASI OCEANICHE" }, { "COASTLINE", "海岸線", "LITORALE" }, { "COAST CITY", "沿岸都市", "CITTÀ COSTIERA" },
    { "METROPOLIS", "大都市", "METROPOLI" }, { "NIGHT HARBOUR", "夜の港", "PORTO NOTTURNO" }, { "ICE COAST", "氷の海岸", "COSTA GHIACCIATA" }, { "TABLE MOUNTAINS", "卓状台地", "ALTOPIANI" }, { "RIVERLAND", "河川地帯", "TERRA DI FIUMI" }, { "DESERT COAST", "砂漠の海岸", "COSTA DESERTICA" },
    { "SHAPE", "形", "FORMA" }, { "ONE ISLAND", "一つの島", "UN'ISOLA" }, { "BAY", "湾", "BAIA" }, { "LAKES", "湖", "LAGHI" }, { "NO SEA", "海なし", "SENZA MARE" }, { "HOW MUCH LAND", "陸地の量", "QUANTA TERRA" }, { "HOW HIGH", "高さ", "ALTEZZA" }, { "CITIES", "都市", "CITTÀ" },
    { "NUMBER", "番号", "NUMERO" }, { "ANOTHER NUMBER", "別の番号", "ALTRO NUMERO" }, { "MAKE THE MAP", "マップを作る", "CREA LA MAPPA" },
    { "COASTS, SLOPES AND BORDERS FIT BY THEMSELVES. IT TAKES THE PLACE OF THE MAP.", "海岸や斜面や境界は自動で合います。今のマップと置き換わります。", "COSTE, PENDII E BORDI SI ADATTANO DA SOLI. SOSTITUISCE LA MAPPA." },
    /* the file */
    { "TEST FLIGHT", "テスト飛行", "VOLO DI PROVA" }, { "SAVE", "保存", "SALVA" }, { "NEW", "新規", "NUOVA" }, { "SAVE AS A NEW MAP", "新しいマップとして保存", "SALVA COME NUOVA" }, { "BORDERS FIT BY THEMSELVES", "境界を自動で合わせる", "BORDI AUTOMATICI" },
    { "ALL BUTTONS", "ボタン一覧", "TUTTI I PULSANTI" }, { "LEAVE THE BUILDER", "ビルダーを終了", "ESCI DALL'EDITOR" }, { "UNSAVED", "未保存", "NON SALVATA" }, { "ONE MOMENT...", "お待ちください", "UN MOMENTO..." },
    { "NOT SAVED. ONCE MORE TO LEAVE", "未保存です。もう一度押すと終了", "NON SALVATA. ANCORA PER USCIRE" }, { "MAP%03d SAVED", "MAP%03d を保存しました", "MAP%03d SALVATA" }, { "MAP%03d ON USB", "MAP%03d をUSBに保存しました", "MAP%03d SU USB" },
    { "MAP%03d ON THE CARD", "MAP%03d をカードに保存しました", "MAP%03d SULLA CARD" }, { "MAP%03d ON CARD 2", "MAP%03d をカード2に保存しました", "MAP%03d SULLA CARD 2" }, { "NO ROOM TO SAVE THE MAP", "保存する空きがありません", "SPAZIO INSUFFICIENTE" },
    { "NOTHING TO UNDO", "元に戻せるものがありません", "NIENTE DA ANNULLARE" }, { "NOT ENOUGH MEMORY", "メモリが足りません", "MEMORIA INSUFFICIENTE" }, { "EIGHT PLACES ARE THE MOST", "場所は8つまでです", "AL MASSIMO OTTO LUOGHI" },
    { "NO ROOM FOR MORE TILES", "タイルをこれ以上入れられません", "NON C'È POSTO PER ALTRI TASSELLI" }, { "NO ROOM FOR MORE TURNED TILES", "回転タイルをこれ以上作れません", "TROPPI TASSELLI RUOTATI" }, { "NO ROOM FOR ITS MODEL", "モデルを入れる空きがありません", "NON C'È POSTO PER IL MODELLO" },
    { "NO TILES.BIN: BUILD AGAIN", "TILES.BINがありません", "MANCA TILES.BIN" }, { "TILES.BIN CANNOT BE READ", "TILES.BINを読めません", "TILES.BIN ILLEGGIBILE" }, { "THERE IS NO SUCH PLACE", "その場所はありません", "LUOGO INESISTENTE" },
    { "30 AIRCRAFT ARE THE MOST", "航空機は30機までです", "AL MASSIMO 30 VELIVOLI" }, { "32 UNITS ON THE GROUND ARE THE MOST", "地上は32までです", "AL MASSIMO 32 UNITÀ A TERRA" },
    /* the buttons */
    { S_PAD " CHOOSE  " S_L2 S_R2 " GROUP  " S_SQUARE " PLACE  " S_CIRCLE " TAKE  " S_CROSS " BACK  " S_SELECT " HELP", S_PAD " 選択  " S_L2 S_R2 " 種類  " S_SQUARE " 場所  " S_CIRCLE " 決定  " S_CROSS " 戻る  " S_SELECT " ヘルプ", S_PAD " SCEGLI  " S_L2 S_R2 " GRUPPO  " S_SQUARE " LUOGO  " S_CIRCLE " PRENDI  " S_CROSS " INDIETRO  " S_SELECT " AIUTO" },
    { S_PAD " CHOOSE  " S_L2 S_R2 " GROUP  " S_SQUARE " SETTINGS  " S_CIRCLE " TAKE  " S_CROSS " BACK  " S_SELECT " HELP", S_PAD " 選択  " S_L2 S_R2 " 種類  " S_SQUARE " 設定  " S_CIRCLE " 決定  " S_CROSS " 戻る  " S_SELECT " ヘルプ", S_PAD " SCEGLI  " S_L2 S_R2 " GRUPPO  " S_SQUARE " OPZIONI  " S_CIRCLE " PRENDI  " S_CROSS " INDIETRO  " S_SELECT " AIUTO" },
    { S_PAD " CHOOSE  " S_CIRCLE " DO IT  " S_L1 S_R1 " TAB  " S_CROSS " BACK TO THE MAP  " S_SELECT " HELP", S_PAD " 選択  " S_CIRCLE " 決定  " S_L1 S_R1 " タブ  " S_CROSS " マップへ  " S_SELECT " ヘルプ", S_PAD " SCEGLI  " S_CIRCLE " CONFERMA  " S_L1 S_R1 " SCHEDA  " S_CROSS " ALLA MAPPA  " S_SELECT " AIUTO" },
    { S_CIRCLE " PUT  " S_SQUARE " TAKE  " S_CROSS " UNDO  " S_L1 S_R1 " TURN  " S_L3 " MIRROR  " S_SELECT " SIZE  " S_TRIANGLE " TILES", S_CIRCLE " 置く  " S_SQUARE " 拾う  " S_CROSS " 元に戻す  " S_L1 S_R1 " 回転  " S_L3 " 反転  " S_SELECT " 大きさ  " S_TRIANGLE " 一覧", S_CIRCLE " METTI  " S_SQUARE " PRENDI  " S_CROSS " ANNULLA  " S_L1 S_R1 " RUOTA  " S_L3 " SPECCHIA  " S_SELECT " MISURA  " S_TRIANGLE " LISTA" },
    { S_CIRCLE " PUT  " S_L1 S_R1 " HEADING  " S_PAD " HEIGHT, SIDE  " S_SELECT " ORDER  " S_CROSS " DROP", S_CIRCLE " 置く  " S_L1 S_R1 " 方位  " S_PAD " 高度と陣営  " S_SELECT " 命令  " S_CROSS " やめる", S_CIRCLE " METTI  " S_L1 S_R1 " DIREZIONE  " S_PAD " QUOTA, LATO  " S_SELECT " ORDINE  " S_CROSS " LASCIA" },
    { S_CIRCLE " PICK UP  " S_SQUARE " SETTINGS  " S_CROSS " TAKE AWAY  " S_TRIANGLE " UNITS", S_CIRCLE " 動かす  " S_SQUARE " 設定  " S_CROSS " 取り除く  " S_TRIANGLE " 一覧", S_CIRCLE " SPOSTA  " S_SQUARE " OPZIONI  " S_CROSS " TOGLI  " S_TRIANGLE " UNITÀ" },
    { S_LEFT " MOVE", S_LEFT " 移動", S_LEFT " MUOVI" }, { S_RIGHT " LOOK ROUND", S_RIGHT " 視点", S_RIGHT " GUARDA" }, { S_L2 S_R2 " FARTHER, NEARER", S_L2 S_R2 " 遠く、近く", S_L2 S_R2 " LONTANO, VICINO" }, { S_PAD " ONE SQUARE", S_PAD " 1マス", S_PAD " UNA CASELLA" },
    { S_CIRCLE " PUT DOWN (HOLD: PAINT)", S_CIRCLE " 置く (押し続けて塗る)", S_CIRCLE " METTI (TIENI: DIPINGI)" }, { S_SQUARE " TAKE FROM THE MAP", S_SQUARE " マップから拾う", S_SQUARE " PRENDI DALLA MAPPA" }, { S_CROSS " UNDO", S_CROSS " 元に戻す", S_CROSS " ANNULLA" },
    { S_TRIANGLE " TILES AND TABS", S_TRIANGLE " タイルとタブ", S_TRIANGLE " TASSELLI E SCHEDE" }, { S_L1 S_R1 " TURN THE PIECE", S_L1 S_R1 " 回転", S_L1 S_R1 " RUOTA IL PEZZO" }, { S_L3 " MIRROR IT", S_L3 " 左右反転", S_L3 " SPECCHIA" }, { S_R3 " FROM ABOVE", S_R3 " 真上から", S_R3 " DALL'ALTO" },
    { S_SELECT " SIZE", S_SELECT " 大きさ", S_SELECT " MISURA" }, { S_START " FILE, TEST FLIGHT", S_START " ファイル、テスト飛行", S_START " FILE, VOLO DI PROVA" }, { S_CIRCLE " PUT DOWN, PICK UP", S_CIRCLE " 置く、動かす", S_CIRCLE " METTI, SPOSTA" }, { S_SQUARE " SETTINGS", S_SQUARE " 設定", S_SQUARE " OPZIONI" },
    { S_CROSS " TAKE AWAY", S_CROSS " 取り除く", S_CROSS " TOGLI" }, { S_L1 S_R1 " HEADING", S_L1 S_R1 " 方位", S_L1 S_R1 " DIREZIONE" }, { S_PAD " UP, DOWN: ALTITUDE", S_PAD " 上下: 高度", S_PAD " SU, GIÙ: QUOTA" }, { S_PAD " LEFT, RIGHT: SIDE", S_PAD " 左右: 陣営", S_PAD " SINISTRA, DESTRA: LATO" },
    { S_L3 " TARGET YES, NO", S_L3 " 目標の有無", S_L3 " BERSAGLIO SÌ, NO" }, { S_SELECT " ORDER", S_SELECT " 命令", S_SELECT " ORDINE" }, { S_TRIANGLE " UNITS AND TABS", S_TRIANGLE " ユニットとタブ", S_TRIANGLE " UNITÀ E SCHEDE" },
};

const char *ew(const char *english)
{
    const u32 tongue = menu_tongue();
    if (!tongue || !english) return english ? english : "";
    for (u32 k = 0; k < AC3_COUNT(k_words); ++k)
        if (k_words[k].en == english || !strcmp(k_words[k].en, english)) return tongue == 1 ? k_words[k].ja : k_words[k].it;
    return english;
}
