#pragma once
// AUTOMATISCH ERZEUGT aus dashboard.html (tools/html2h.py) - nicht von Hand aendern.
static const char HTML_SEITE[] = R"DASH(<!doctype html>
<html lang="de">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="theme-color" content="#120a26">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>Parcours 1</title>
<script type="importmap">{"imports":{"three":"https://cdn.jsdelivr.net/npm/three@0.160.0/build/three.module.js","three/addons/":"https://cdn.jsdelivr.net/npm/three@0.160.0/examples/jsm/"}}</script>
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@700&family=Outfit:wght@400..700&display=swap" media="print" onload="this.media='all'">
<style>
/* Aufbau wie eine Fahrzeug-App: Modell als Buehne, darunter Status, Schnellaktionen, Karten, Tab-Leiste. */
:root{
  --bg:#0c0d1b;--bg2:#1b1238;--card:#252644;--card2:#38365d;--card3:#4a4672;--line:rgba(229,221,255,.12);
  --ink:#f6f2ff;--muted:#c3b9e2;--faint:#9086b4;--blue:#ff8fb3;--red:#ff3b3b;--ok:#72ead5;
  --pink:#ffb5c8;--plum:#362d50;--creme:#fff9cb;--lav:#d5caf7;--teal:#72ead5;
  --sonne:linear-gradient(100deg,#ffd27b 0%,#fe9746 28%,#fe6789 58%,#e841a6 85%,#b65be0 110%);
  --amb:#72ead5;--amb2:rgba(114,234,213,.16);
  --mono:"SF Mono",ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;
  --sans:Outfit,"Avenir Next",-apple-system,BlinkMacSystemFont,"Segoe UI",Arial,sans-serif;
  --disp:"Barlow Condensed","Avenir Next Condensed","Roboto Condensed","Arial Narrow",Impact,sans-serif;
  --ease:cubic-bezier(.16,1,.3,1);
  --tabh:64px;
}
body.amp-o{--amb:#ff9f0a;--amb2:rgba(255,159,10,.18)}
body.amp-r{--amb:#ff3b3b;--amb2:rgba(255,59,48,.22)}
*{box-sizing:border-box;margin:0;padding:0}
html{background:var(--bg)}
body{background:var(--bg);color:var(--ink);font:15px/1.4 var(--sans);-webkit-font-smoothing:antialiased;-webkit-tap-highlight-color:transparent;overscroll-behavior:none}
button{font:inherit;color:inherit;background:none;border:0;cursor:pointer;-webkit-tap-highlight-color:transparent}
button:focus-visible{outline:2px solid var(--blue);outline-offset:2px}
svg.i{width:24px;height:24px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}
.lbl{font:600 11px var(--sans);letter-spacing:.08em;text-transform:uppercase;color:var(--muted)}

/* ---------- Buehne ---------- */
#stage{position:relative;height:58vh;height:58svh;min-height:380px;overflow:hidden;background:radial-gradient(90% 70% at 50% 40%,#151a24,var(--bg) 75%)}
#gl{position:absolute;inset:0;width:100%;height:100%;display:block;touch-action:none;cursor:grab}
#gl:active{cursor:grabbing}
#load{position:absolute;inset:0;display:grid;place-items:center;text-align:center;padding:40px;color:var(--muted);font:13px var(--sans);pointer-events:none}
#stage::before{content:"";position:absolute;inset:0;z-index:1;pointer-events:none;background:radial-gradient(50% 40% at 50% 78%,var(--amb2),transparent 70%);transition:background 1.2s;mix-blend-mode:screen}
#stage::after{content:"";position:absolute;inset:auto 0 0;z-index:1;height:38%;background:linear-gradient(transparent,var(--bg) 92%);pointer-events:none}
.top{position:absolute;inset:0 0 auto;z-index:3;display:flex;justify-content:space-between;align-items:flex-start;padding:calc(18px + env(safe-area-inset-top)) 20px 0;pointer-events:none}
.top>*{pointer-events:auto}
.name{font:700 26px/1.1 var(--sans);letter-spacing:-.02em}
.name small{display:flex;align-items:center;gap:8px;margin-top:6px;font:500 13px var(--sans);color:var(--muted);letter-spacing:0}
.name small i{position:relative;width:8px;height:8px;border-radius:50%;background:var(--faint)}
body.live .name small i{background:var(--amb)}
body.live .name small i::after{content:"";position:absolute;inset:-4px;border-radius:50%;border:2px solid var(--amb);opacity:0;animation:ping 2.4s var(--ease) infinite}
@keyframes ping{0%{transform:scale(.4);opacity:.9}100%{transform:scale(1.7);opacity:0}}
body.lost .name small i{background:var(--red)}
.round{width:44px;height:44px;border-radius:50%;display:grid;place-items:center;background:rgba(255,255,255,.07);border:1px solid var(--line);backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);transition:background .2s,color .2s}
.round:hover{background:rgba(255,255,255,.14)}
.round.on{background:var(--ink);color:#111}
.hero{position:absolute;left:0;right:0;bottom:18px;z-index:3;text-align:center;pointer-events:none;padding:0 20px}
#hl{font:700 30px/1.1 var(--sans);letter-spacing:-.02em;overflow:hidden}
#hl b{display:block;font-weight:inherit;transition:transform .6s var(--ease),opacity .4s}
#hl.swap b{transform:translateY(60%);opacity:0}
#sub{margin-top:6px;font:14px var(--sans);color:var(--muted)}
.hint{position:absolute;left:20px;top:calc(96px + env(safe-area-inset-top));z-index:3;pointer-events:none;font:12px var(--sans);color:var(--faint);transition:opacity .6s}
#stage.used .hint{opacity:0}

/* Schaltpunkte direkt am Modell */
.hs{position:absolute;left:0;top:0;z-index:2;display:flex;align-items:center;gap:7px;margin:-15px 0 0 -15px;padding:4px 11px 4px 4px;border-radius:16px;background:rgba(10,12,16,.62);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);border:1px solid var(--line);white-space:nowrap;opacity:0;visibility:hidden;transition:opacity .5s,background .2s;will-change:transform}
#stage.ready .hs{opacity:1;visibility:visible}
.hs:hover{background:var(--ink);color:#111}
.hs i{width:22px;height:22px;border-radius:50%;display:grid;place-items:center;background:rgba(255,255,255,.1)}
.hs i::after{content:"";width:8px;height:8px;border-radius:50%;background:var(--muted);transition:background .3s}
.hs.on i{background:rgba(47,134,255,.3);animation:pulse 2s infinite}
.hs.on i::after{background:var(--blue)}
#hs_l.on i{background:var(--amb2);animation:none}#hs_l.on i::after{background:var(--amb)}
@keyframes pulse{0%{box-shadow:0 0 0 0 rgba(47,134,255,.5)}100%{box-shadow:0 0 0 12px rgba(47,134,255,0)}}
.hs b{font:600 12px var(--sans)}
.hs em{font:500 12px var(--sans);font-style:normal;opacity:.6;margin-left:4px}

/* ---------- Inhalt ---------- */
#pane{position:relative;z-index:4;padding:0 16px calc(var(--tabh) + 28px + env(safe-area-inset-bottom));max-width:560px;margin:-6px auto 0}
.tab{display:none;animation:in .45s var(--ease)}
.tab.on{display:block}
@keyframes in{from{opacity:0;transform:translateY(10px)}}
h2.t{font:700 28px var(--sans);letter-spacing:-.02em;margin:18px 4px 14px}
.card{background:var(--card);border-radius:22px;padding:16px;margin-bottom:12px;border:1px solid var(--line)}
.ch{display:flex;justify-content:space-between;align-items:center;margin-bottom:10px}
.ch b{font:650 16px var(--sans)}

/* Schnellaktionen */
.qa{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin:4px 0 16px}
.qb{display:flex;flex-direction:column;align-items:center;gap:9px;padding:6px 0;font:500 12px var(--sans);color:var(--muted);transition:color .2s}
.qb .c{position:relative;width:64px;height:64px;border-radius:50%;display:grid;place-items:center;background:var(--card2);color:var(--ink);border:1px solid var(--line);transition:background .25s,transform .15s,color .25s}
.qb:hover .c{background:var(--card3)}
.qb:active .c{transform:scale(.93)}
.qb.on .c{background:var(--blue);border-color:transparent;color:#fff;box-shadow:0 8px 26px rgba(255,143,179,.35)}
.qb.on{color:var(--ink)}
.qb.danger .c{color:var(--red)}
.qb.danger:hover .c{background:var(--red);color:#fff}
.qb .c::after{content:"";position:absolute;inset:-4px;border-radius:50%;border:2px solid transparent;border-top-color:var(--blue);opacity:0;transition:opacity .2s}
.qb.busy .c::after{opacity:1;animation:spin .8s linear infinite}
.qb.done .c{background:var(--ok);color:#06281b}
@keyframes spin{to{transform:rotate(360deg)}}

/* Hinweis bei Not-Aus / Fehler */
#alert{display:none;align-items:center;gap:12px;padding:14px 14px 14px 16px;border-radius:20px;background:rgba(255,59,48,.12);border:1px solid rgba(255,59,48,.4);margin-bottom:14px}
body.amp-r #alert{display:flex}
#alert svg{color:var(--red)}
#alert div{flex:1;font:14px var(--sans)}
#alert div b{display:block;font-weight:650}
#alert div span{color:var(--muted);font-size:13px}
#alert button{height:38px;padding:0 16px;border-radius:19px;background:var(--red);color:#fff;font:650 13px var(--sans)}

/* Fahrweg */
.way{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:10px 0}
.way+.way{border-top:1px solid var(--line)}
.mzv{font:700 22px var(--sans);font-variant-numeric:tabular-nums;letter-spacing:-.02em;text-align:right;white-space:nowrap}
.mzv small{display:block;font:12px var(--sans);color:var(--muted);letter-spacing:0;margin-top:2px}
.mzv.run{color:var(--blue)}
.mzh{font:13px var(--sans);color:#f5a524;padding-top:10px}.mzh:empty{display:none}
.mzh.err{color:var(--red)}
.way span{font:14px var(--sans)}
.way span small{display:block;color:var(--muted);font-size:12px;margin-top:2px}
.seg{display:flex;padding:3px;border-radius:14px;background:var(--bg);flex:none}
.seg button{height:34px;padding:0 14px;border-radius:11px;font:600 13px var(--sans);color:var(--muted);transition:background .3s,color .3s}
.seg button.on{background:var(--ink);color:#111}

/* Zustandsliste */
.row{display:flex;align-items:center;gap:14px;width:100%;padding:12px 0;text-align:left}
.row+.row{border-top:1px solid var(--line)}
.row .ic{width:38px;height:38px;border-radius:12px;display:grid;place-items:center;background:var(--card2);color:var(--muted);flex:none}
.row .ic svg{width:20px;height:20px}
.row.on .ic{color:var(--blue);background:rgba(47,134,255,.14)}
.row .tx{flex:1;min-width:0}
.row .tx b{display:block;font:600 14px var(--sans)}
.row .tx small{display:block;font:13px var(--sans);color:var(--muted);margin-top:1px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.row .bar{height:3px;border-radius:2px;background:var(--card3);margin-top:7px;overflow:hidden;display:none}
.row .bar i{display:block;height:100%;width:0;background:var(--blue);transition:width .2s linear}
.row.timer .bar{display:block}
.row>svg{color:var(--faint);width:18px;height:18px}
.dot{width:8px;height:8px;border-radius:50%;background:var(--amb);flex:none}

/* Kennzahlen */
.stats{display:grid;grid-template-columns:repeat(3,1fr)}
.stats div+div{border-left:1px solid var(--line);padding-left:14px}
.stats b{display:block;font:700 22px var(--sans);letter-spacing:-.02em;font-variant-numeric:tabular-nums;margin-top:6px}
.stats small{font:12px var(--sans);color:var(--muted)}

/* Einstellen */
.saved{font:13px var(--sans);color:var(--muted);margin:-4px 4px 14px}
.act header{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-bottom:4px}
.act header b{font:650 16px var(--sans)}
.act header small{display:block;font:12px var(--sans);color:var(--muted);margin-top:2px}
.act header button{height:34px;padding:0 14px;border-radius:17px;background:var(--blue);color:#fff;font:600 12px var(--sans);flex:none}
.act header button.sec{background:var(--card2);color:var(--ink)}
.act header button:active{transform:scale(.96)}
.rng{padding:12px 0 2px}
.rng label{display:flex;justify-content:space-between;font:13px var(--sans);color:var(--muted);margin-bottom:6px}
.rng label output{font:600 13px var(--mono);color:var(--ink)}
.rng label output.chg::after{content:" ●";color:var(--blue)}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:28px;background:none;cursor:pointer;touch-action:pan-y}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:linear-gradient(90deg,var(--blue) var(--p,50%),var(--card3) var(--p,50%))}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:linear-gradient(90deg,var(--blue) var(--p,50%),var(--card3) var(--p,50%))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:24px;height:24px;margin-top:-9px;border-radius:50%;background:#fff;box-shadow:0 2px 10px rgba(0,0,0,.5)}
input[type=range]::-moz-range-thumb{width:24px;height:24px;border:0;border-radius:50%;background:#fff}
.tg{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:12px 0 2px;font:13px var(--sans);color:var(--muted)}
.sw{flex:none;width:52px;height:32px;border-radius:16px;background:var(--card3);position:relative;transition:background .3s}
.sw::after{content:"";position:absolute;top:4px;left:4px;width:24px;height:24px;border-radius:50%;background:#fff;transition:transform .4s var(--ease)}
.sw.on{background:var(--blue)}.sw.on::after{transform:translateX(20px)}
.arc{display:block;width:100%;height:96px;margin:6px 0 0}
.lamp{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-top:12px}
.lamp button{height:56px;border-radius:14px;background:var(--card2);font:600 12px var(--sans);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:6px;border:1px solid transparent;transition:background .2s,border-color .2s}
.lamp button:hover{background:var(--card3)}
.lamp button.on{border-color:var(--blue)}
.lamp i{width:14px;height:14px;border-radius:50%;background:var(--c);box-shadow:0 0 12px var(--c)}
.lamp button[data-f="a"] i{background:conic-gradient(#34d399,#ff9f0a,#ff3b30,#34d399);box-shadow:none}
.lamp button[data-f="0"] i{background:none;border:2px solid var(--faint);box-shadow:none}
.keys{color:var(--muted);font-size:13px;line-height:1.9}
kbd{font:600 11px var(--mono);background:var(--card2);border:1px solid var(--line);border-radius:5px;padding:2px 6px;margin-right:3px;color:var(--ink)}
.btn{height:44px;border-radius:22px;background:var(--card2);font:600 14px var(--sans);transition:background .2s}
.btn:hover{background:var(--card3)}
.wide{width:100%;margin-top:12px}

/* System */
.grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:12px}
.grid .card{margin:0}
.grid .v{font:700 22px/1.15 var(--sans);letter-spacing:-.02em;margin-top:8px;font-variant-numeric:tabular-nums}
.grid .s{font:12px var(--sans);color:var(--muted);margin-top:3px}
.bars{display:inline-flex;gap:3px;align-items:flex-end;height:14px;margin-left:8px}
.bars i{width:4px;border-radius:1px;background:var(--card3)}
.bars i.on{background:var(--ink)}
.fwst{display:flex;align-items:center;gap:10px;font:650 15px var(--sans)}
.fwst i{width:9px;height:9px;border-radius:50%;background:var(--ok)}
.fwst.warn i{background:#ff9f0a}
.kv{margin-top:12px}
.kv div{display:flex;justify-content:space-between;gap:12px;padding:9px 0;border-top:1px solid var(--line);font:13px var(--mono)}
.kv span:first-child{color:var(--muted);font-family:var(--sans)}
.kv span:last-child{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
#otamsg{font:13px var(--sans);color:#ff9f0a;margin-top:10px}
#otamsg:empty{display:none}
details{margin-top:12px}
details summary{font:13px var(--sans);color:var(--muted);cursor:pointer}
details input{width:100%;height:40px;margin-top:10px;padding:0 12px;border-radius:12px;background:var(--bg);border:1px solid var(--line);font:12px var(--mono);color:var(--ink)}
#scope{display:block;width:100%;height:180px}
.log{font:12px/1.9 var(--mono);max-height:240px;overflow:auto}
.log div{display:flex;gap:14px;white-space:nowrap}
.log span:first-child{color:var(--faint)}

/* Tab-Leiste */
#tabs{position:fixed;z-index:8;left:50%;bottom:calc(12px + env(safe-area-inset-bottom));transform:translateX(-50%);display:flex;gap:4px;padding:6px;border-radius:26px;background:rgba(22,26,34,.78);border:1px solid var(--line);backdrop-filter:blur(22px) saturate(1.5);-webkit-backdrop-filter:blur(22px) saturate(1.5);box-shadow:0 18px 50px rgba(0,0,0,.55)}
#tabs button{position:relative;min-width:96px;height:52px;border-radius:20px;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:3px;font:600 11px var(--sans);color:var(--muted);transition:background .25s,color .25s}
#tabs button svg{width:22px;height:22px}
#tabs button.on{background:rgba(255,255,255,.09);color:var(--ink)}
#tabs u{position:absolute;top:8px;right:28px;width:7px;height:7px;border-radius:50%;background:#ff9f0a;display:none}
#tabs .alert u{display:block}

.xm{display:flex;align-items:center;gap:14px}
.xm .ic{width:44px;height:44px;border-radius:14px;display:grid;place-items:center;background:var(--card2);font-size:22px;flex:none}
.xm .tx{flex:1;min-width:0}.xm .tx b{display:block;font:650 15px var(--sans)}.xm .tx small{display:block;font:13px var(--sans);color:var(--muted);margin-top:2px}
body.xmas .xm .ic{background:linear-gradient(140deg,#c81d25,#1f7a3a)}
.up{display:flex;gap:8px;margin-top:12px}
.up .btn{flex:1;height:40px;font-size:13px}
.prog{height:4px;border-radius:2px;background:var(--card3);margin-top:10px;overflow:hidden;display:none}
.prog i{display:block;height:100%;width:0;background:var(--blue);transition:width .2s}
.prog.on{display:block}
.sen{display:flex;align-items:center;gap:14px}
.sen .led{position:relative;width:46px;height:46px;border-radius:50%;flex:none;background:var(--card2);border:1px solid var(--line);display:grid;place-items:center;transition:background .15s,box-shadow .15s}
.sen .led::after{content:"";width:16px;height:16px;border-radius:50%;background:var(--faint);transition:background .15s}
.sen.on .led{background:rgba(52,211,153,.16);box-shadow:0 0 0 6px rgba(52,211,153,.08),0 0 24px rgba(52,211,153,.35)}
.sen.on .led::after{background:var(--ok);box-shadow:0 0 12px var(--ok)}
.sen.off .led::after{background:var(--card3)}
.sen .tx{flex:1;min-width:0}.sen .tx b{display:block;font:650 17px var(--sans)}.sen .tx small{display:block;font:12px var(--mono);color:var(--muted);margin-top:3px}
.sen .n{text-align:right}.sen .n b{display:block;font:700 26px var(--sans);font-variant-numeric:tabular-nums;letter-spacing:-.02em}.sen .n small{font:11px var(--sans);color:var(--muted)}
.sen.hit .led{background:rgba(255,255,255,.2);box-shadow:0 0 0 10px rgba(255,255,255,.06),0 0 30px rgba(255,255,255,.5)}
.sen.hit .led::after{background:#fff}
.sen .n b.bump{animation:bump .5s var(--ease)}
@keyframes bump{30%{transform:scale(1.25);color:var(--ok)}}
#sen_t{display:block;width:100%;height:34px;margin-top:12px}
#hs_k.on i{background:rgba(52,211,153,.25);animation:none}#hs_k.on i::after{background:var(--ok)}
#snow{position:fixed;inset:0;z-index:7;pointer-events:none;display:none}
body.xmas #snow{display:block}
body.xmas #stage{background:radial-gradient(90% 70% at 50% 40%,#18233a,var(--bg) 75%)}
#toast{position:fixed;left:50%;top:calc(16px + env(safe-area-inset-top));z-index:20;background:var(--ink);color:#111;font:600 13px var(--sans);padding:11px 18px;border-radius:20px;opacity:0;visibility:hidden;transform:translate(-50%,-14px);transition:opacity .3s,visibility .3s,transform .5s var(--ease)}
#toast.show{opacity:1;visibility:visible;transform:translate(-50%,0)}

/* Claude: schwebendes Symbol, solange ein Sprachauftrag laeuft, und Chatfenster */
#cl{position:fixed;z-index:9;right:18px;bottom:calc(var(--tabh) + 30px + env(safe-area-inset-bottom));width:54px;height:54px;border-radius:50%;display:grid;place-items:center;background:#1f1a17;border:1px solid rgba(217,119,87,.45);box-shadow:0 12px 34px rgba(0,0,0,.55);opacity:0;visibility:hidden;transform:scale(.6);transition:opacity .3s,visibility .3s,transform .4s var(--ease)}
#cl.show{opacity:1;visibility:visible;transform:none}
#cl svg{width:30px;height:30px}
#cl.run svg{animation:clspin 2.4s linear infinite}
#cl.run::after{content:"";position:absolute;inset:-5px;border-radius:50%;border:2px solid rgba(217,119,87,.55);animation:clpuls 1.6s ease-out infinite}
#cl b{position:absolute;top:-2px;right:-2px;width:14px;height:14px;border-radius:50%;background:#d97757;border:2px solid var(--bg);display:none}
#cl.neu b{display:block}
@keyframes clspin{to{transform:rotate(360deg)}}
@keyframes clpuls{from{opacity:1;transform:scale(1)}to{opacity:0;transform:scale(1.35)}}
#clw{position:fixed;z-index:21;right:18px;bottom:calc(var(--tabh) + 94px + env(safe-area-inset-bottom));width:min(400px,calc(100vw - 36px));max-height:min(560px,calc(100dvh - 200px));display:flex;flex-direction:column;border-radius:22px;background:rgba(22,26,34,.94);border:1px solid var(--line);backdrop-filter:blur(22px);-webkit-backdrop-filter:blur(22px);box-shadow:0 24px 60px rgba(0,0,0,.6);opacity:0;visibility:hidden;transform:translateY(14px);transition:opacity .25s,visibility .25s,transform .4s var(--ease)}
#clw.show{opacity:1;visibility:visible;transform:none}
#clw header{display:flex;align-items:center;gap:10px;padding:14px 16px;border-bottom:1px solid var(--line);font-weight:600}
#clw header svg{width:22px;height:22px}
#clw header small{flex:1;color:var(--muted);font-weight:400;font-size:12px}
#clw header button{width:30px;height:30px;border-radius:50%;background:var(--card3);font-size:18px;line-height:1}
#cll{overflow:auto;padding:14px 16px;display:flex;flex-direction:column;gap:10px}
#cll .q,#cll .a{max-width:88%;padding:9px 13px;border-radius:16px;white-space:pre-wrap;overflow-wrap:anywhere}
#cll .q{align-self:flex-end;background:var(--blue);border-bottom-right-radius:5px}
#cll .a{align-self:flex-start;background:var(--card3);border-bottom-left-radius:5px}
#cll .a.err{background:rgba(255,59,48,.25)}
#cll .s{font:11px/1.5 var(--mono);color:var(--muted);border-left:2px solid rgba(217,119,87,.5);padding-left:9px;overflow-wrap:anywhere}
#cll .c{font-size:12px;color:#d97757}#cll .c.ok{color:#8ff0d6;font-weight:700}#cll .c.err{color:#ff8a80;font-weight:700}
#cll .leer{color:var(--faint);text-align:center;padding:20px 0}
@media (min-width:980px){#cl{bottom:24px;right:24px}#clw{bottom:90px;right:24px}}

/* Grosser Bildschirm: Modell links, Inhalt rechts */
@media (min-width:980px){
  body{display:grid;grid-template-columns:1fr 460px;height:100vh;height:100dvh;overflow:hidden}
  #stage{height:100%;min-height:0}
  #stage::after{display:none}
  #pane{margin:0;max-width:none;height:100%;overflow:auto;padding:calc(84px + env(safe-area-inset-top)) 22px 40px;background:var(--bg2);border-left:1px solid var(--line)}
  #tabs{left:auto;right:22px;transform:none;top:18px;bottom:auto;width:416px;justify-content:space-between}
  #tabs button{flex:1;min-width:0;height:44px;flex-direction:row;gap:8px;font-size:13px}
  #tabs button svg{width:18px;height:18px}
  #tabs u{top:10px;right:16px}
  .hero{bottom:34px}
  #hl{font-size:40px}
  h2.t{margin-top:4px}
}
@media (max-width:420px){.qb .c{width:58px;height:58px}#tabs button{min-width:84px}.seg button{padding:0 11px}}

/* =====================================================================================================
   HUD-Gestaltung: Sonnenuntergang (Violett -> Magenta -> Orange), Creme-Versalien, schraege Kanten, sparsames HUD.
   Regel: Alarmrot (--red) gibt es nur fuer Stoerungen, nie als Schmuck. Tuerkis = aktiv, Rosa = Auswahl.
   ===================================================================================================== */
.disp,h2.t,#hl,.name,.ch b,.act header b,#hud b,.slam b,.stats b,.grid .v,.mzv,.sen .n b,.qb,#tabs button,#bau,.lbl{font-family:var(--disp)}
#stage{background:#120a26}
#stage::before{display:none}
#stage::after{height:30%;background:linear-gradient(transparent,rgba(12,13,27,.92))}
#gl{transition:filter .6s}
.name{font-size:34px;font-weight:700;text-transform:uppercase;letter-spacing:.01em;line-height:.95;background:var(--sonne);-webkit-background-clip:text;background-clip:text;color:transparent;filter:drop-shadow(0 2px 10px rgba(12,13,27,.55))}
.name small{color:var(--ink);font:500 13px var(--sans);text-transform:none}
.name small i{background:var(--faint)}
.round{border-radius:12px;background:rgba(12,13,27,.55);border-color:rgba(255,181,200,.25)}
.round.on{background:var(--pink);color:var(--plum)}
.werk{display:flex;gap:8px}
#hl{font-weight:700;font-size:40px;text-transform:uppercase;letter-spacing:.005em;color:var(--creme);text-shadow:0 2px 16px rgba(12,13,27,.7)}
#sub{color:var(--ink);text-shadow:0 1px 8px #0c0d1b}
.hint{display:none}

/* HUD links oben: drei duenne Balken mit runder Marke */
#hud{position:absolute;z-index:3;left:20px;top:calc(92px + env(safe-area-inset-top));width:230px;pointer-events:none;display:grid;gap:9px;transition:opacity .4s}
.vit{display:flex;align-items:center;gap:0}
.vit>svg{width:26px;height:26px;padding:5px;border-radius:50%;background:#0c0d1b;color:var(--v);flex:none;z-index:1;fill:none;stroke:currentColor;stroke-width:2.2;stroke-linecap:round;stroke-linejoin:round}
.vit div{flex:1;height:8px;margin-left:-5px;background:rgba(12,13,27,.62);position:relative;overflow:hidden}
.vit i{position:absolute;inset:0 auto 0 0;width:0;background:var(--v);transition:width .35s var(--ease)}
.vit span{width:76px;padding-left:9px;font:600 12px var(--sans);color:#fff;text-shadow:0 1px 5px #0c0d1b;font-variant-numeric:tabular-nums;white-space:nowrap}
/* HUD rechts oben: Sterne = Schwere der Stoerung, darunter der Kugelzaehler */
#wanted{position:absolute;z-index:3;right:20px;top:calc(74px + env(safe-area-inset-top));text-align:right;pointer-events:none}
#stars{display:flex;justify-content:flex-end;gap:3px}
#stars svg{width:25px;height:25px;fill:rgba(12,13,27,.45);stroke:rgba(255,255,255,.28);stroke-width:1.2;transition:fill .2s}
#stars svg.on{fill:#fff;stroke:#fff;filter:drop-shadow(0 0 7px rgba(255,255,255,.55));animation:sternrein .3s var(--ease)}
body.amp-r #stars svg.on{animation:sternrein .3s var(--ease),stern 1s steps(2,jump-none) .3s infinite}
@keyframes sternrein{from{transform:scale(2.2);opacity:0}}
@keyframes stern{from{opacity:1}to{opacity:.3}}
#geld{display:block;margin-top:5px;font-size:38px;font-weight:700;line-height:1;color:#fff;letter-spacing:.02em;font-variant-numeric:tabular-nums;text-shadow:0 2px 10px rgba(12,13,27,.8)}
#geld small{font:600 12px var(--sans);letter-spacing:0;color:var(--lav);display:block;margin-top:3px}
#geld.plus span{display:inline-block;animation:bump .5s var(--ease)}
#hq{display:none;pointer-events:auto;margin-top:10px;height:44px;padding:0 20px;border-radius:22px;background:var(--red);color:#fff;font:700 14px var(--sans);box-shadow:0 8px 28px rgba(255,59,59,.45)}
body.amp-r #hq{display:inline-block}
/* Minimap links unten */
#mapw{position:absolute;z-index:3;left:20px;bottom:20px;width:230px;height:146px;border-radius:14px;overflow:hidden;background:rgba(56,40,84,.62);backdrop-filter:blur(8px);-webkit-backdrop-filter:blur(8px);border:2px solid rgba(12,13,27,.75);pointer-events:none;transition:background .4s,opacity .4s}
#mmap{display:block;width:100%;height:100%}
body.amp-r #mapw{background:rgba(150,28,34,.62);animation:karte 1s steps(2,jump-none) infinite}
@keyframes karte{to{background:rgba(96,16,28,.62)}}
.hs{border-radius:8px;background:rgba(12,13,27,.68);border-color:rgba(255,181,200,.22)}
.hs:hover{background:var(--pink);color:var(--plum)}
.hs.on i{background:rgba(114,234,213,.25);animation:none}.hs.on i::after{background:var(--teal)}
#hs_k{pointer-events:auto}
/* Waehrend des Aufbaus ruht das HUD */
#stage.baut #hud,#stage.baut #mapw,#stage.baut .hero,#stage.baut #geld,#stage.baut #stars{opacity:0}
.hero,#geld,#stars{transition:opacity .5s}
#bau{position:absolute;z-index:4;left:20px;right:20px;bottom:24px;display:none;align-items:flex-end;gap:16px;color:var(--creme);text-transform:uppercase}
#stage.baut #bau{display:flex}
#bau_n{font-size:78px;font-weight:700;line-height:.8;background:var(--sonne);-webkit-background-clip:text;background-clip:text;color:transparent;font-variant-numeric:tabular-nums}
#bau .bt{flex:1;min-width:0;font-size:26px;font-weight:700;line-height:1}
#bau .bt small{display:block;font:500 13px var(--sans);text-transform:none;color:var(--lav);margin-bottom:5px}
#bau .bp{height:4px;margin-top:10px;background:rgba(255,255,255,.16);max-width:420px}#bau_p{height:100%;width:0;background:linear-gradient(90deg,#8c3bc0,#e841a6,#fe9746,#feb747)}
#bau_x{height:44px;padding:0 20px;border-radius:22px;background:var(--pink);color:var(--plum);font:600 14px var(--sans);text-transform:none}

/* Grosser Moment: Not-Aus, quittiert, Zeit gemessen. Verdeckt nie Bedienelemente (keine Klickflaeche). */
.slam{position:fixed;inset:0;z-index:18;display:grid;place-content:center;text-align:center;pointer-events:none;opacity:0;visibility:hidden}
.slam.show{visibility:visible;animation:slam var(--dauer,2.6s) both}
.slam::before{content:"";position:absolute;left:0;right:0;top:50%;height:190px;transform:translateY(-50%);background:linear-gradient(90deg,transparent,rgba(12,13,27,.82) 22%,rgba(12,13,27,.82) 78%,transparent)}
.slam b{position:relative;display:block;padding:0 .08em;font-size:clamp(54px,10vw,132px);line-height:.9;font-weight:700;text-transform:uppercase;background:var(--sonne);-webkit-background-clip:text;background-clip:text;color:transparent}
.slam.show b{animation:slamb .55s var(--ease) both}
.slam span{position:relative;display:block;margin-top:12px;font:600 17px var(--sans);color:var(--creme)}
.slam.not b{background:none;color:#ff4040}
.slam.ok b{background:linear-gradient(180deg,#d6fff6,#72ead5);-webkit-background-clip:text;background-clip:text}
@keyframes slam{0%{opacity:0}8%,78%{opacity:1}100%{opacity:0}}
@keyframes slamb{from{transform:scale(1.7);filter:blur(10px)}}
body.halt #gl{filter:saturate(.35) contrast(1.1)}

/* Bedienseite */
#pane{background:linear-gradient(160deg,#1b1238 0%,#251641 45%,#3a1b4b 100%)}
.card{position:relative;border-radius:16px;background:linear-gradient(180deg,#38365d,#2f2e52 30%,#252644 65%,#1f1f38);border:0;box-shadow:0 1px 0 rgba(255,255,255,.09) inset}
.ch b,.act header b{font-size:22px;font-weight:700;text-transform:uppercase;color:var(--creme);line-height:1}
.act header b{display:block}
h2.t{font-size:46px;font-weight:700;text-transform:uppercase;line-height:.95;background:var(--sonne);-webkit-background-clip:text;background-clip:text;color:transparent;width:max-content}
.lbl{font:600 12px var(--sans);letter-spacing:0;text-transform:none;color:var(--lav)}
.stats b,.grid .v,.mzv,.sen .n b{font-weight:700;letter-spacing:.01em;color:#fff}
.stats b{font-size:28px}.grid .v{font-size:28px}.mzv{font-size:28px;line-height:1}.sen .n b{font-size:36px;line-height:1}
.sen .tx b{font-size:16px}
/* Schnellaktionen wie Kacheln im Auswahlrad: aktiv = tuerkis, gedrueckt = rosa Rahmen */
.qa{gap:10px;margin:4px 0 18px}
.qb{gap:0;padding:0;background:linear-gradient(180deg,#4b2f54,#31223e);border-radius:12px;min-height:92px;justify-content:center;font-size:17px;font-weight:700;text-transform:uppercase;color:var(--creme);outline:2px solid transparent;transition:outline-color .15s,background .25s,color .2s,box-shadow .25s,transform .12s}
.qb .c,.qb:hover .c,.qb.on .c,.qb.done .c,.qb.danger:hover .c{width:46px;height:44px;background:none;border:0;box-shadow:none;color:inherit}
.qb .c svg{width:28px;height:28px}
.qb:hover{outline-color:#fff;color:#fff}.qb:active{transform:scale(.96)}
.qb.on{background:linear-gradient(180deg,#8ff3e1,#4fd3bc);color:#0c2b2c;box-shadow:0 0 26px rgba(114,234,213,.35)}
.qb.done{outline-color:var(--pink)}
.qb.danger{background:linear-gradient(180deg,#a51f2b,#70151c);color:#fff}.qb.danger .c,.qb.danger:hover .c{color:#fff}
.qb .c::after{inset:2px;border-top-color:currentColor}
#tabs{border-radius:14px;padding:5px;background:rgba(20,12,40,.86);border-color:rgba(255,181,200,.16)}
#tabs button{border-radius:8px;transform:skewX(-9deg);font-size:15px;font-weight:700;text-transform:uppercase;color:var(--lav)}
#tabs button>*{transform:skewX(9deg)}
#tabs button.on{background:var(--pink);color:var(--plum)}
.seg{border-radius:10px;background:rgba(12,13,27,.55)}.seg button{border-radius:8px;height:38px}
.seg button.on{background:var(--pink);color:var(--plum)}
.sw{background:#17142c}.sw.on{background:#e06fa6}
.btn{background:rgba(229,221,255,.12);color:var(--ink)}.btn:hover{background:rgba(229,221,255,.22)}
.act header button{background:var(--pink);color:var(--plum);height:38px}.act header button.sec{background:rgba(229,221,255,.14);color:var(--ink)}
.row .ic,.lamp button,.xm .ic,kbd{background:rgba(12,13,27,.42)}
.row.on .ic{background:rgba(114,234,213,.16);color:var(--teal)}
.row{transition:background .15s}.row:hover{background:linear-gradient(90deg,rgba(229,221,255,.12),transparent)}
#alert{background:linear-gradient(90deg,#8d1822,#5b1220);border:0;border-radius:14px;color:#fff}
#alert svg{color:#fff}#alert div span{color:#ffd9d9}
#alert button{height:44px;border-radius:22px;background:#fff;color:#7a121c;font-weight:700;font-size:14px}
#toast{background:var(--creme);color:var(--plum);border-radius:10px;font-size:14px}
#clw{background:rgba(30,19,56,.96);border-radius:16px}#cll .q{color:var(--plum)}
@media (min-width:980px){
  #pane{border-left:6px solid #1d002e;padding-top:calc(92px + env(safe-area-inset-top))}
  #wanted{top:24px;right:24px}.top{padding-left:24px}#hud,#mapw{left:24px}#mapw{bottom:24px;width:270px;height:172px}
  .name{font-size:46px}.top{right:auto;gap:0;flex-direction:column}.werk{position:fixed;left:24px;top:232px}
  .hero{left:310px;right:24px;bottom:30px;text-align:right}#hl{font-size:64px;line-height:.95}#sub{font-size:15px}
  #hud{top:112px}#bau{left:24px;right:24px;bottom:30px}#bau_n{font-size:128px}#bau .bt{font-size:44px}
  .slam{right:460px}#toast{left:calc((100vw - 460px)/2)}
}
@media (max-width:979px){
  #stage{height:64svh}
  .top{padding:calc(12px + env(safe-area-inset-top)) 16px 0}.name{font-size:30px}
  #hud{left:16px;top:calc(74px + env(safe-area-inset-top));width:172px;gap:6px}.vit>svg{width:22px;height:22px;padding:4px}.vit div{height:6px}.vit span{width:62px;font-size:11px}
  #wanted{right:16px;top:calc(68px + env(safe-area-inset-top))}#stars svg{width:20px;height:20px}#geld{font-size:32px}
  #mapw{left:16px;bottom:22px;width:138px;height:94px}
  .hero{left:166px;right:16px;padding:0;bottom:24px;text-align:right}#hl{font-size:32px}#sub{font-size:12px}
  .hs span b,#geld small,#hs_k,#hs_l{display:none}.hs em{margin:0;opacity:1}.slam{bottom:38svh}
  #bau{left:16px;right:16px}#bau_n{font-size:60px}#bau .bt{font-size:21px}
}
@media (prefers-reduced-motion:reduce){*{transition:none!important;animation:none!important}}
</style>
</head>
<body>
<svg width="0" height="0" style="position:absolute">
 <symbol id="i-play" viewBox="0 0 24 24"><path d="M8 5.5v13l10.5-6.5z" fill="currentColor" stroke="none"/></symbol>
 <symbol id="i-stop" viewBox="0 0 24 24"><rect x="7" y="7" width="10" height="10" rx="2" fill="currentColor" stroke="none"/></symbol>
 <symbol id="i-drop" viewBox="0 0 24 24"><circle cx="12" cy="7.5" r="3.5"/><path d="M12 13.5v7M8.5 17l3.5 3.5 3.5-3.5"/></symbol>
 <symbol id="i-bulb" viewBox="0 0 24 24"><path d="M9 18h6M10 21h4M12 3a6 6 0 0 0-3.5 10.9c.6.4 1 1.1 1 1.8V16h5v-.3c0-.7.4-1.4 1-1.8A6 6 0 0 0 12 3z"/></symbol>
 <symbol id="i-power" viewBox="0 0 24 24"><path d="M12 3v8M6.3 6.3a8 8 0 1 0 11.4 0"/></symbol>
 <symbol id="i-home" viewBox="0 0 24 24"><path d="M4 10.5 12 4l8 6.5V20h-5v-6H9v6H4z"/></symbol>
 <symbol id="i-sliders" viewBox="0 0 24 24"><path d="M4 6h9M17 6h3M4 12h3M11 12h9M4 18h11M19 18h1"/><circle cx="15" cy="6" r="2"/><circle cx="9" cy="12" r="2"/><circle cx="17" cy="18" r="2"/></symbol>
 <symbol id="i-pulse" viewBox="0 0 24 24"><path d="M3 12h4l3-7 4 14 3-7h4"/></symbol>
 <symbol id="i-eye" viewBox="0 0 24 24"><path d="M2 12s3.6-6.5 10-6.5S22 12 22 12s-3.6 6.5-10 6.5S2 12 2 12z"/><circle cx="12" cy="12" r="3"/></symbol>
 <symbol id="i-chev" viewBox="0 0 24 24"><path d="M9 6l6 6-6 6"/></symbol>
 <symbol id="i-lift" viewBox="0 0 24 24"><path d="M12 21V4M7.5 8.5 12 4l4.5 4.5M8 21h8"/></symbol>
 <symbol id="i-gate" viewBox="0 0 24 24"><path d="M5 20V8M19 20V8M5 12h9"/><circle cx="17" cy="12" r="2"/></symbol>
 <symbol id="i-wifi" viewBox="0 0 24 24"><path d="M2.5 9a14 14 0 0 1 19 0M5.5 12.5a9.5 9.5 0 0 1 13 0M8.8 16a5 5 0 0 1 6.4 0"/><circle cx="12" cy="19" r="1" fill="currentColor"/></symbol>
 <symbol id="i-chip" viewBox="0 0 24 24"><rect x="6" y="6" width="12" height="12" rx="2"/><path d="M9 2.5V6M15 2.5V6M9 18v3.5M15 18v3.5M2.5 9H6M2.5 15H6M18 9h3.5M18 15h3.5"/></symbol>
 <symbol id="i-check" viewBox="0 0 24 24"><path d="M5 12.5l4.5 4.5L19 7.5"/></symbol>
 <symbol id="i-warn" viewBox="0 0 24 24"><path d="M12 3.5 2.5 20h19z"/><path d="M12 10v4.5M12 17.2v.3"/></symbol>
</svg>

<div id="stage">
 <canvas id="gl"></canvas>
 <div id="load">Lade 3D-Modell …</div>
 <div class="top">
  <div class="name">Parcours 1<small><i></i><span id="conn">verbinde …</span></small></div>
  <div class="werk"><button class="round" id="bau_r" title="Aufbau zeigen (B)" aria-label="Aufbau-Animation zeigen"><svg class="i"><use href="#i-play"/></svg></button>
  <button class="round" id="follow" title="Kugel folgen (F)" aria-label="Kugel folgen"><svg class="i"><use href="#i-eye"/></svg></button></div>
 </div>
 <div id="hud">
  <div class="vit" style="--v:#f3abc2"><svg viewBox="0 0 24 24"><use href="#i-lift"/></svg><div><i id="v_a"></i></div><span id="v_at">Aufzug aus</span></div>
  <div class="vit" style="--v:#72ead5"><svg viewBox="0 0 24 24"><use href="#i-wifi"/></svg><div><i id="v_w"></i></div><span id="v_wt">WLAN –</span></div>
  <div class="vit" style="--v:#b39bff"><svg viewBox="0 0 24 24"><use href="#i-gate"/></svg><div><i id="v_s"></i></div><span id="v_st">Stopp zu</span></div>
 </div>
 <div id="wanted"><div id="stars" role="img" aria-label="Keine Störung"></div><div id="geld"><span id="g_n">000000</span><small id="g_s">Kugeln durch</small></div><button id="hq" data-c="q">Alle Fehler quittieren</button></div>
 <div id="mapw"><canvas id="mmap"></canvas></div>
 <div id="bau"><div id="bau_n">01</div><div class="bt"><small>Bauschritt</small><span id="bau_t">Grundplatte</span><div class="bp"><div id="bau_p"></div></div></div><button id="bau_x">Überspringen</button></div>
 <div class="hint">Ziehen dreht · Teile antippen schaltet</div>
 <button class="hs" id="hs_a" data-c="a"><i></i><span><b>Aufzug</b><em></em></span></button>
 <button class="hs" id="hs_s" data-c="s"><i></i><span><b>Stoppstelle</b><em></em></span></button>
 <button class="hs" id="hs_w" data-c="w"><i></i><span><b>Weiche 1</b><em></em></span></button>
 <button class="hs" id="hs_h" data-c="h"><i></i><span><b>Weiche 2</b><em></em></span></button>
 <button class="hs" id="hs_k" data-go="cfg"><i></i><span><b>Sensor</b><em></em></span></button>
 <button class="hs" id="hs_l" data-c="l"><i></i><span><b>Licht</b><em></em></span></button>
 <div class="hero"><div id="hl"><b id="hlt">Verbinde …</b></div><p id="sub">Parcours 1 wird gesucht</p></div>
</div>

<main id="pane">
 <!-- ===== Anlage ===== -->
 <section class="tab on" id="t_home">
  <div id="alert"><svg class="i"><use href="#i-warn"/></svg><div><b id="al_t">Not-Aus aktiv</b><span id="al_s">Alle Motoren sind aus</span></div><button data-c="q">Quittieren</button></div>
  <div class="qa">
   <button class="qb" id="qb_a" data-c="a"><span class="c"><svg class="i"><use id="qb_ai" href="#i-play"/></svg></span><span id="qb_at">Starten</span></button>
   <button class="qb" id="qb_s" data-c="s"><span class="c"><svg class="i"><use href="#i-drop"/></svg></span>Kugel frei</button>
   <button class="qb" id="qb_l" data-c="l"><span class="c"><svg class="i"><use href="#i-bulb"/></svg></span>Licht</button>
   <button class="qb danger" id="qb_x" data-c="x"><span class="c"><svg class="i"><use href="#i-power"/></svg></span>Not-Aus</button>
  </div>

  <div class="card" id="sen_c">
   <div class="sen" id="sen"><span class="led"></span><span class="tx"><b id="sen_s">Kugelsensor</b><small id="sen_p">–</small></span><span class="n"><b id="sen_n">0</b><small>Kugeln durch</small></span></div>
   <canvas id="sen_t" title="Sensor, letzte 20 Sekunden"></canvas>
   <div class="rng" id="emp_r" style="padding-top:10px"><label><span>Empfindlichkeit</span><output id="emp_o">–</output></label><input type="range" id="emp" min="1" max="10" step="1"></div>
  </div>

  <div class="card" id="ls_c">
   <div class="sen" id="ls"><span class="led"></span><span class="tx"><b id="ls_s">Lichtschranke</b><small id="ls_p">–</small></span><span class="n"><b id="ls_n">0</b><small>Murmeln gezählt</small></span></div>
   <div class="up" style="padding-top:12px"><button class="btn" data-c="z">Zähler auf 0</button><button class="btn" data-c="k">Neu einlernen</button></div>
  </div>

  <div class="card" id="mz_c">
   <div class="ch"><b>Zeitmessung</b><span class="lbl" id="mz_t">–</span></div>
   <div class="way"><span>Shock oben → unten<small>A6 bis A8 · <i id="mz1n">0</i> Messungen</small></span><b class="mzv" id="mz1">–<small>–</small></b></div>
   <div class="way"><span>Lichtschranke → unten<small>A7 bis A8 · <i id="mz2n">0</i> Messungen</small></span><b class="mzv" id="mz2">–<small>–</small></b></div>
   <div class="mzh" id="mz_h"></div>
   <div class="up" style="padding-top:12px"><button class="btn" data-c="q">Alle Störungen quittieren</button></div>
  </div>

  <div class="card">
   <div class="ch"><b>Fahrweg</b><span class="lbl" id="way_s">–</span></div>
   <div class="way"><span>Weiche 1<small>oben, vor dem Looping</small></span><div class="seg" data-c="w" data-f="weiche"><button data-v="1">Looping</button><button data-v="2">Vorbei</button></div></div>
   <div class="way"><span>Weiche 2<small>Mitte</small></span><div class="seg" data-c="h" data-f="hebel"><button data-v="1">Spirale</button><button data-v="2">S-Kurve</button></div></div>
  </div>

  <div class="card">
   <div class="ch"><b>Zustand</b><span class="lbl" id="z_t">–</span></div>
   <button class="row" id="z_a" data-go="cfg"><span class="ic"><svg class="i"><use href="#i-lift"/></svg></span><span class="tx"><b>Kettenaufzug</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_s" data-go="cfg"><span class="ic"><svg class="i"><use href="#i-gate"/></svg></span><span class="tx"><b>Stoppstelle</b><small>–</small><span class="bar"><i id="s_p"></i></span></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_k" data-go="cfg"><span class="ic"><svg class="i"><use href="#i-eye"/></svg></span><span class="tx"><b>Kugelsensor</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_l" data-go="cfg"><span class="ic"><svg class="i"><use href="#i-bulb"/></svg></span><span class="tx"><b>Licht</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_c" data-go="sys"><span class="ic"><svg class="i"><use href="#i-wifi"/></svg></span><span class="tx"><b>Verbindung</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_ls" data-go="cfg"><span class="ic"><svg class="i"><use href="#i-eye"/></svg></span><span class="tx"><b>Lichtschranke (A7)</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_m" data-go="sys"><span class="ic"><svg class="i"><use href="#i-chip"/></svg></span><span class="tx"><b>M5Stack-Panel</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
   <button class="row" id="z_f" data-go="sys"><span class="ic"><svg class="i"><use href="#i-chip"/></svg></span><span class="tx"><b>Software</b><small>–</small></span><svg class="i"><use href="#i-chev"/></svg></button>
  </div>

  <div class="card">
   <div class="xm"><span class="ic">🎄</span><span class="tx"><b>Weihnachtsmodus</b><small id="xm_s">–</small></span><button class="sw" id="xm_b" data-c="j" aria-label="Weihnachtsmodus"></button></div>
   <div class="up"><button class="btn" id="up_b">Lied hochladen (MP3)</button><button class="btn" id="up_d" style="flex:0 0 auto;padding:0 16px">Löschen</button></div>
   <div class="rng" style="padding-top:14px"><label><span>Lautstärke</span><output id="vol_o">–</output></label><input type="range" id="vol" min="0" max="100" step="1"></div>
   <input type="file" id="up_f" accept="audio/*,.mp3" hidden>
   <div class="prog" id="up_p"><i></i></div>
  </div>

  <div class="card stats">
   <div><small>Aufzug gelaufen</small><b id="k_run">00:00</b></div>
   <div><small>Kugeln durch</small><b id="k_sw">0</b></div>
   <div><small>Giga online</small><b id="k_up">–</b></div>
  </div>
 </section>

 <!-- ===== Einstellen ===== -->
 <section class="tab" id="t_cfg">
  <h2 class="t">Einstellen</h2>
  <p class="saved" id="cfg_s">Lade Werte vom Giga …</p>
  <div id="cfg_l"></div>
  <div class="card act">
   <header><div><b>Statuslampe oben</b><small>RGB-Modul: R an A0/D18, G an A1/D19, B an A2, „–“ an GND</small></div></header>
   <div class="lamp" id="lamp">
    <button data-f="a"><i></i>Auto</button>
    <button data-f="g" style="--c:#34d399"><i></i>Grün</button>
    <button data-f="o" style="--c:#ff9f0a"><i></i>Orange</button>
    <button data-f="r" style="--c:#ff3b30"><i></i>Rot</button>
    <button data-f="b" style="--c:#2f86ff"><i></i>Blau</button>
    <button data-f="w" style="--c:#fff"><i></i>Weiß</button>
    <button data-f="0"><i></i>Aus</button>
   </div>
  </div>
  <button class="btn wide" id="cfg_r">Alles auf Startwerte zurücksetzen</button>
 </section>

 <!-- ===== System ===== -->
 <section class="tab" id="t_sys">
  <h2 class="t">System</h2>
  <div class="grid">
   <div class="card"><div class="lbl">WLAN</div><div class="v"><span id="k_wl">–</span><span class="bars" id="k_bars"><i style="height:4px"></i><i style="height:7px"></i><i style="height:10px"></i><i style="height:14px"></i></span></div><div class="s" id="k_wls">–</div></div>
   <div class="card"><div class="lbl">Datenvolumen</div><div class="v" id="k_dat">–</div><div class="s" id="k_dat_s">vom Giga, geschätzt</div></div>
  </div>
  <div class="card">
   <div class="fwst" id="f_st"><i></i><span id="f_auto">–</span></div>
   <div class="kv">
    <div><span>Läuft</span><span id="f_ver">–</span></div>
    <div><span>GitHub</span><span id="f_gh">–</span></div>
    <div><span>Gebaut</span><span id="f_date">–</span></div>
    <div><span>Adresse</span><span id="f_ip">–</span></div>
   </div>
   <div id="otamsg"></div>
   <button class="btn wide" id="ghbtn">Jetzt von GitHub laden</button>
   <details><summary>Von eigener Adresse laden</summary><input id="url" spellcheck="false" autocomplete="off"><button class="btn wide" id="urlbtn">Update starten</button></details>
  </div>
  <div class="card" style="padding:12px 0 6px"><div class="lbl" style="padding:0 16px 6px">Verlauf · letzte 2 Minuten</div><canvas id="scope"></canvas></div>
  <div class="card"><div class="lbl" style="margin-bottom:8px">Ereignisse</div><div class="log" id="log"></div></div>
  <div class="card"><div class="lbl" style="margin-bottom:8px">Tastatur</div>
   <p class="keys"><kbd>Leertaste</kbd>Start / Stopp<br><kbd>S</kbd>Kugel frei <kbd>W</kbd>Weiche 1 <kbd>H</kbd>Weiche 2<br><kbd>L</kbd>Licht <kbd>F</kbd>Kugel folgen <kbd>X</kbd>Not-Aus<br><kbd>Q</kbd>Alle Fehler quittieren <kbd>B</kbd>Aufbau zeigen<br><kbd>1</kbd><kbd>2</kbd><kbd>3</kbd>Anlage / Einstellen / System</p></div>
 </section>
</main>

<nav id="tabs">
 <button class="on" data-t="home"><svg class="i"><use href="#i-home"/></svg>Anlage</button>
 <button data-t="cfg"><svg class="i"><use href="#i-sliders"/></svg>Einstellen</button>
 <button data-t="sys" id="tab_sys"><u></u><svg class="i"><use href="#i-pulse"/></svg>System</button>
</nav>
<canvas id="snow"></canvas>
<div id="toast" role="status"></div>
<div class="slam" id="slam" aria-hidden="true"><b></b><span></span></div>
<svg width="0" height="0" style="position:absolute"><symbol id="i-claude" viewBox="0 0 24 24"><path stroke="#d97757" stroke-width="2.6" stroke-linecap="round" fill="none" d="M12 2.5v6M12 15.5v6M2.5 12h6M15.5 12h6M5.3 5.3l4.2 4.2M14.5 14.5l4.2 4.2M18.7 5.3l-4.2 4.2M9.5 14.5l-4.2 4.2"/></symbol></svg>
<button id="cl" aria-label="Claude-Chat"><svg><use href="#i-claude"/></svg><b></b></button>
<div id="clw" role="dialog" aria-label="Claude"><header><svg><use href="#i-claude"/></svg>Claude<small id="clst"></small><button id="clx" aria-label="Schliessen">×</button></header><div id="cll"><div class="leer">Noch kein Sprachauftrag.</div></div></div>

<script>
/* ===================== Daten, Steuerung, Anzeige ===================== */
(()=>{
const $=id=>document.getElementById(id),B=document.body;
const DPR=()=>Math.min(devicePixelRatio||1,3);
const MONO=getComputedStyle(document.documentElement).getPropertyValue('--mono');
const P1=window.P1={S:null,events:[],cmd:null,view:'o',amp:'g'};
const SEN=[];let polling=false,UPL=false,lastOk=0,lat=0,runMs=0,runSince=null,swc=0,up=null,stT=0,ota='',UPD=0,TAKT=8000,TAB='home';

const dur=s=>{s=Math.max(0,Math.floor(s));const h=Math.floor(s/3600),m=Math.floor(s%3600/60),x=s%60;return(h?h+':':'')+String(m).padStart(2,'0')+':'+String(x).padStart(2,'0')};
/* Grosser Schriftzug: art = titel | ok | not | '' */
let sl;function slam(t,u,art,ms){const e=$('slam');clearTimeout(sl);e.className='slam';e.offsetWidth;e.firstChild.textContent=t;e.lastChild.textContent=u||'';e.style.setProperty('--dauer',(ms||2600)+'ms');e.className='slam show '+(art||'');sl=setTimeout(()=>e.className='slam',ms||2600);}
P1.slam=slam;
$('stars').innerHTML='<svg viewBox="0 0 24 24"><path d="M12 2.2l3 6.5 7.1.8-5.300 4.800 1.500 7-6.300-3.600-6.300 3.600 1.500-7L1.900 9.500 9 8.700z"/></svg>'.repeat(6);
/* Sterne = Schwere: 1 kein Internet, 3 Zeitmessung/Update, 4 Kugelstau, 5 M5 weg, 6 Not-Aus */
const schwere=s=>s.notaus?6:s.m5==='verloren'&&s.ampel==='r'?5:s.stau?4:s.ampel==='r'?3:s.ampel==='o'?1:0;
function hud(s,p){
  const n=schwere(s);[...$('stars').children].forEach((e,i)=>e.classList.toggle('on',i>=6-n));$('stars').setAttribute('aria-label',n?'Störungsstufe '+n+' von 6: '+(s.grund||''):'Keine Störung');
  B.classList.toggle('halt',!!s.notaus);
  const v=Math.round((CFG.aufzug_pwm===undefined?200:CFG.aufzug_pwm)/2.55);$('v_a').style.width=(s.aufzug?v:0)+'%';$('v_at').textContent=s.aufzug?'Aufzug '+v+' %':'Aufzug aus';
  const w=Math.max(0,Math.min(100,(s.rssi+90)*2));$('v_w').style.width=w+'%';$('v_wt').textContent='WLAN '+Math.round(w)+' %';
  const g=$('g_n'),k=String(s.kugeln||0).padStart(6,'0');if(g.textContent!==k){g.textContent=k;const e=$('geld');e.classList.remove('plus');e.offsetWidth;e.classList.add('plus');}
  $('g_s').textContent=s.ls!==undefined?'Kugeln durch · Lichtschranke '+s.ls:'Kugeln durch';
  if(p&&s.notaus&&!p.notaus)slam('Gestoppt','Not-Aus · alle Motoren aus','not',3000);
}
let tt;function toast(m,ms){const t=$('toast');t.textContent=m;t.classList.add('show');clearTimeout(tt);tt=setTimeout(()=>t.classList.remove('show'),ms||2400);}
function log(m){const l=$('log');const d=document.createElement('div');d.innerHTML='<span>'+new Date().toLocaleTimeString('de-DE')+'</span><span></span>';d.lastChild.textContent=m;l.prepend(d);while(l.children.length>80)l.lastChild.remove();}
function head(t,sub){$('sub').textContent=sub;const h=$('hl'),b=$('hlt');if(h._t===t)return;h._t=t;h.classList.add('swap');setTimeout(()=>{b.textContent=t;h.classList.remove('swap');},300);}
const hsSet=(k,on,txt)=>{const e=$('hs_'+k);e.classList.toggle('on',on);e.querySelector('em').textContent=txt;};
const rowSet=(id,on,txt)=>{const r=$(id);r.classList.toggle('on',on);r.querySelector('small').textContent=txt;};

/* Verlauf (nur gezeichnet, wenn System offen ist) */
const sc=$('scope'),sg=sc.getContext('2d'),WIN=120000;
const CH=[['Aufzug',s=>s.aufzug],['Stopp',s=>s.stopp],['Vorbei',s=>s.weiche===2],['S-Kurve',s=>s.hebel===2],['Licht',s=>s.leds]];
const samples=[];
function sSize(){sc.width=Math.round(sc.clientWidth*DPR());sc.height=Math.round(sc.clientHeight*DPR());}
function sDraw(now){
  const d=DPR(),w=sc.width,h=sc.height;if(!w)return;sg.clearRect(0,0,w,h);
  const L=80*d,rh=h/CH.length,X=t=>L+(w-L-12*d)*(1-(now-t)/WIN);
  sg.font=(11*d)+'px '+MONO;
  CH.forEach(([n,f],ci)=>{
    const y0=ci*rh,hi=y0+rh*.28,lo=y0+rh*.72;
    sg.fillStyle='#c3b9e2';sg.fillText(n,16*d,y0+rh/2+4*d);
    if(ci){sg.strokeStyle='rgba(255,255,255,.06)';sg.lineWidth=1;sg.beginPath();sg.moveTo(0,Math.round(y0)+.5);sg.lineTo(w,Math.round(y0)+.5);sg.stroke();}
    sg.strokeStyle=ci===0?'#ff8fb3':'#f3f5f9';sg.lineWidth=2*d;sg.beginPath();let on=false,py=0;
    for(let i=0;i<samples.length;i++){const sm=samples[i],x0=X(sm.t),x1=i+1<samples.length?X(samples[i+1].t):X(now);if(x1<L)continue;if(!sm.s){on=false;continue;}
      const y=f(sm.s)?hi:lo,xa=Math.max(x0,L);if(!on){sg.moveTo(xa,y);on=true;}else if(y!==py){sg.lineTo(xa,py);sg.lineTo(xa,y);}sg.lineTo(x1,y);py=y;}
    sg.stroke();
  });
}
setInterval(()=>{const n=performance.now();samples.push({t:n,s:P1.S&&Date.now()-lastOk<4000?P1.S:null});while(samples.length&&n-samples[0].t>WIN+5000)samples.shift();if(TAB==='sys')sDraw(n);},250);
addEventListener('resize',()=>{if(TAB==='sys')sSize();});

/* Anzeige */
const ROUTE=s=>[s.weiche===2?'am Looping vorbei':'durch den Looping',s.hebel===2?'über die S-Kurve':'durch die Spirale'];
function render(s){
  const p=P1.S;P1.S=s;hud(s,p);
  const amp=s.ampel||'g';B.classList.toggle('amp-o',amp==='o');B.classList.toggle('amp-r',amp==='r');P1.amp=amp;
  $('al_t').textContent=s.notaus?'Not-Aus aktiv':s.m5==='verloren'?'Verbindung zum M5Stack verloren':s.stau?'Störung: Kugelstau':'Störung';$('al_s').textContent=s.notaus?'Alle Motoren sind aus und bleiben nach dem Quittieren aus':(s.grund||'unbekannt');
  B.classList.toggle('run',s.aufzug);
  const r=ROUTE(s);
  if(s.notaus)head('Not-Aus','Alle Motoren aus · erst quittieren, dann starten');
  else if(s.upd>0)head('Update kommt','Startet in '+s.upd+' s · jede Bedienung verschiebt es');
  else head(s.aufzug?'In Betrieb':'Bereit',s.aufzug?'Kugeln fahren '+r[0]+' und '+r[1]:'Alles bereit für die nächste Fahrt');
  $('qb_a').classList.toggle('on',s.aufzug);$('qb_at').textContent=s.aufzug?'Anhalten':'Starten';$('qb_ai').setAttribute('href',s.aufzug?'#i-stop':'#i-play');
  $('qb_l').classList.toggle('on',s.leds);$('qb_s').classList.toggle('on',s.stopp);
  document.querySelectorAll('.seg').forEach(g=>[...g.children].forEach(b=>b.classList.toggle('on',+b.dataset.v===s[g.dataset.f])));
  $('way_s').textContent=(s.weiche===2?'Vorbei':'Looping')+' · '+(s.hebel===2?'S-Kurve':'Spirale');
  rowSet('z_a',s.aufzug,s.aufzug?'Läuft · fördert Kugeln nach oben':'Aus');
  rowSet('z_l',s.leds,!s.leds?'Aus':amp==='g'?'An · Status ok':amp==='o'?'Blinkt langsam · kein Internet':'Blinkt schnell · '+(s.notaus?'Not-Aus':'Fehler'));
  hsSet('a',s.aufzug,s.aufzug?'läuft':'aus');hsSet('s',s.stopp,s.stopp?'offen':'zu');
  hsSet('w',false,s.weiche===2?'Vorbei':'Looping');hsSet('h',false,s.hebel===2?'S-Kurve':'Spirale');hsSet('l',s.leds,s.leds?({g:'ok',o:'offline',r:'Fehler'})[amp]:'aus');
  if(s.aufzug&&!runSince)runSince=Date.now();if(!s.aufzug&&runSince){runMs+=Date.now()-runSince;runSince=null;}
  up={v:s.uptime,at:Date.now()};
  const q=s.rssi>=-55?4:s.rssi>=-67?3:s.rssi>=-75?2:1,ql=['','Schwach','Mittel','Gut','Sehr gut'][q];
  $('k_wl').textContent=ql;[...$('k_bars').children].forEach((e,i)=>e.classList.toggle('on',i<q));
  $('k_wls').textContent=s.rssi+' dBm · Antwort in '+lat+' ms';
  if(s.m1){
   const fz=ms=>(ms/1000).toFixed(2).replace('.',',')+' s';
   const sp=(ms,mm)=>mm&&ms?(mm/ms*3.6).toFixed(1).replace('.',',')+' km/h':'Strecke eintragen';
   const seg=(i,m,mm)=>{const e=$('mz'+i),run=m[3]>0;e.classList.toggle('run',run);
     e.firstChild.textContent=run?fz(m[4]):m[1]?fz(m[0]):'–';
     e.lastChild.textContent=run?'läuft'+(m[3]>1?' · '+m[3]+' Murmeln':''):m[1]?sp(m[0],mm)+' · Ø '+fz(m[2]):'noch keine Messung';
     $('mz'+i+'n').textContent=m[1];};
   seg(1,s.m1,s.st[0]);seg(2,s.m2,s.st[1]);
   $('mz_t').textContent=s.mstoer?'Störung':s.m1[3]||s.m2[3]?'Murmel unterwegs':'Bereit';
   const h=$('mz_h');h.classList.toggle('err',!!s.mstoer);h.textContent=s.mstoer?s.grund:(s.mh||'');
   if(p&&p.m1){
    if(s.m1[1]>p.m1[1]||s.m2[1]>p.m2[1]){const i=s.m1[1]>p.m1[1]?0:1,m=i?s.m2:s.m1;if(s.ampel!=='r'&&TAB==='home')slam(fz(m[0]),(i?'Lichtschranke':'Stoppstelle')+' bis Ziel'+(s.st[i]?' · '+sp(m[0],s.st[i]):''),'',2200);}
    if(s.m1[1]>p.m1[1])log('Shock oben → unten: '+fz(s.m1[0])+(s.st[0]?' · '+sp(s.m1[0],s.st[0]):''));
    if(s.m2[1]>p.m2[1])log('Lichtschranke → unten: '+fz(s.m2[0])+(s.st[1]?' · '+sp(s.m2[0],s.st[1]):''));
    if(s.mstoer&&!p.mstoer){log('Störung: '+s.grund);toast('Störung Zeitmessung');}
    if(s.mh&&s.mh!==p.mh)log('Hinweis: '+s.mh);
   }
  }
  if(s.ls!==undefined){
   const lt=s.lsb?'Blockiert · Murmel hängt?':s.lsu?'Murmel im Strahl':'Strahl frei';
   rowSet('z_ls',!!s.lsu,s.ls+' Murmeln · '+lt);
   const e=$('ls');e.classList.toggle('on',!!s.lsu&&!s.lsb);e.classList.toggle('off',!!s.lsb);
   $('ls_s').textContent=lt;
   $('ls_p').textContent='A7 · letzte '+s.lsd+' ms im Strahl'+(s.lss?' · '+s.lss+' Störspitzen gefiltert':'');
   const nb=$('ls_n');if(nb.textContent!==String(s.ls)){nb.textContent=s.ls;nb.classList.remove('bump');nb.offsetWidth;nb.classList.add('bump');}
   if(p&&p.ls!==undefined&&s.ls>p.ls)log((s.ls-p.ls>1?(s.ls-p.ls)+' Murmeln':'Murmel')+' durch die Lichtschranke · '+s.ls);
  }
  rowSet('z_m',s.m5==='ok',({ok:'Verbunden über MQTT · synchron',warte:'MQTT verbunden · wartet auf Lebenszeichen',getrennt:'Gefunden, aber nicht verbunden',verloren:'Verbindung verloren · Anlage gestoppt',aus:'Nicht gefunden'})[s.m5]||'–');
  rowSet('z_c',false,'WLAN '+ql.toLowerCase()+' · '+(amp==='o'?'kein Internet':'online')+' · '+lat+' ms');
  if(s.daten!==undefined){const b=s.daten+s.abrufe*7000;$('k_dat').textContent=b<1e6?Math.round(b/1e3)+' KB':(b/1e6).toFixed(1)+' MB';if(s.uptime>60)$('k_dat_s').textContent='≈ '+(b/s.uptime*3.6/1e3).toFixed(1)+' MB pro Stunde';}
  $('f_ver').textContent=s.version;$('f_gh').textContent=s.github||'–';$('f_date').textContent=s.datum;$('f_ip').textContent=s.ip;
  const pend=s.auto&&s.github&&s.github!==s.version;
  const fw=!s.auto?'Lokale Version · kein Auto-Update':pend?(s.upd>0?'Update startet in '+s.upd+' s':s.upd<0?'Update bereit · startet, wenn 30 s nichts läuft':'Update gefunden'):'Aktuell · Auto-Update an';
  $('f_auto').textContent=fw;$('f_st').classList.toggle('warn',!s.auto||pend);rowSet('z_f',false,fw+' · '+s.version);
  [...$('lamp').children].forEach(b=>b.classList.toggle('on',b.dataset.f===(s.lampe||'a')));
  if(s.upd>0&&!(UPD>0))slam('Update kommt','In '+s.upd+' s startet der Giga neu und ist ein paar Minuten weg','ok',4500);
  else if(s.upd<0&&!UPD)toast('Update bereit · startet, wenn 30 s nichts läuft',5000);
  UPD=s.upd||0;
  ota=s.ota||(UPD>0&&UPD<6?'Update startet':'');$('otamsg').textContent=ota;$('tab_sys').classList.toggle('alert',!!(pend||ota));
  $('z_t').textContent=amp==='g'?'Alles ok':amp==='o'?'Offline':'Achtung';
  if(p){
    const ev=k=>P1.events.push(k);
    if(p.version!==s.version){log('Neue Firmware '+s.version);toast('Neue Firmware '+s.version);}
    if(p.aufzug!==s.aufzug){log(s.aufzug?'Aufzug gestartet':'Aufzug gestoppt');ev('a');stT=Date.now();}
    if(p.weiche!==s.weiche){log('Weiche 1 → '+(s.weiche===2?'Vorbei':'Looping'));swc++;ev('w');}
    if(p.hebel!==s.hebel){log('Weiche 2 → '+(s.hebel===2?'S-Kurve':'Spirale'));swc++;ev('h');}
    if(p.stopp!==s.stopp){log(s.stopp?'Stoppstelle offen':'Stoppstelle zu');swc++;ev('s');stT=Date.now();}
    if(p.leds!==s.leds){log(s.leds?'Licht an':'Licht aus');ev('l');}
    if(p.ampel!==s.ampel)log('Status: '+({g:'alles ok',o:'kein Internet',r:s.grund||'Fehler'})[amp]);
    if(p.ota!==s.ota&&s.ota)log(s.ota);
  }else log('Verbunden · '+s.ip);
  $('k_sw').textContent=s.kugeln!==undefined?s.kugeln:swc;
  rowSet('z_k',!!s.kugel,(!s.sensor?'Aus · gibt ohne Prüfung frei':s.kugel?'Kugel wartet':'Keine Kugel')+(s.pegel?' · '+s.pegel:''));
  {const e=$('sen');e.classList.toggle('on',!!s.kugel);e.classList.toggle('off',!s.sensor);
   const shock=s.styp===1,hit=shock&&s.stoss<700;e.classList.toggle('hit',hit);
   $('sen_s').textContent=shock?(hit?'Stoß! Kugel angekommen':s.kugel?'Kugel wartet':'Warte auf Kugel'):(s.kugel?'Kugel erkannt':'Keine Kugel');
   if(s.flanken!==undefined){const now=performance.now();if(P1.fl){const d=(s.flanken-P1.fl[0])/((now-P1.fl[1])/1000);P1.fr=Math.round(d);}P1.fl=[s.flanken,now];}
   $('sen_p').textContent=(shock?'Shock · ':'Reflex · ')+(s.pegel||'')+(shock&&P1.fr!==undefined?' · '+P1.fr+' Zucker/s':'')+(s.sensor?' · Automatik prüft':' · Prüfung aus');
   $('emp_r').style.display=shock?'':'none';
   const nb=$('sen_n');if(nb.textContent!==String(s.kugeln)){nb.textContent=s.kugeln;nb.classList.remove('bump');nb.offsetWidth;nb.classList.add('bump');}
   hsSet('k',!!s.kugel||hit,hit?'Stoß':s.kugel?'Kugel':'leer');SEN.push([performance.now(),!!s.kugel||hit]);}
  B.classList.toggle('xmas',!!s.weihnacht);$('xm_b').classList.toggle('on',!!s.weihnacht);
  const lm=s.lied?Math.floor(s.lied/60)+':'+String(s.lied%60).padStart(2,'0'):'';
  if(!UPL)$('xm_s').textContent=!s.lied?'Noch kein Lied auf dem Giga · erst hochladen':s.weihnacht?'Es schneit · Lied läuft ('+lm+')':'Lied auf dem Giga ('+lm+') · Schnee und Musik';
  if(p&&p.weihnacht!==s.weihnacht)log(s.weihnacht?'Weihnachtsmodus an':'Weihnachtsmodus aus');
  if(p&&p.kugeln!==undefined&&s.kugeln>p.kugeln)P1.events.push('s');
  tick();
}
/* Stoppstelle: Countdown bis zur naechsten automatischen Freigabe */
function tick(){
  const s=P1.S;if(!s)return;let t='Geschlossen',w=0,on=false;
  if(s.stopp){t='Offen · Kugel rollt';on=true;}
  else if(s.aufzug&&CFG.stopp_auto!==0){if(stT){const left=TAKT-(Date.now()-stT);w=Math.min(1,Math.max(0,1-left/TAKT));t=left>900?'Nächste Kugel in '+Math.ceil(left/1000)+' s':'Nächste Kugel gleich';}else t='Gibt automatisch Kugeln frei';}
  const r=$('z_s');r.classList.toggle('on',on);r.classList.toggle('timer',w>0);r.querySelector('small').textContent=t;$('s_p').style.width=(w*100).toFixed(1)+'%';
  $('v_s').style.width=(on?100:w*100).toFixed(1)+'%';$('v_st').textContent=on?'Stopp offen':w?'Kugel '+Math.ceil(TAKT*(1-w)/1000)+' s':'Stopp zu';
}
setInterval(tick,200);
setInterval(()=>{
  $('k_run').textContent=dur((runMs+(runSince?Date.now()-runSince:0))/1000);
  if(up)$('k_up').textContent=dur(up.v+(Date.now()-up.at)/1000);
  const ok=Date.now()-lastOk<4000;B.classList.toggle('live',ok);B.classList.toggle('lost',!ok&&!!lastOk);
  const a=P1.amp,S=P1.S;
  $('conn').textContent=!ok?(lastOk?'Getrennt':'Verbinde …'):a==='r'?(S&&S.notaus?'Not-Aus':'Fehler'):a==='o'?'Verbunden · kein Internet':UPD<0?'Verbunden · Update bereit':'Verbunden · gerade aktualisiert';
  if(!ok&&lastOk){B.classList.remove('run');if(ota)head('Update läuft','Neue Software wird installiert · dauert ein paar Minuten');else head('Getrennt','Giga nicht erreichbar · bist du im Hotspot?');}
  else if(!lastOk&&performance.now()>5000)head('Getrennt','Giga nicht erreichbar · bist du im Hotspot?');
},1000);

/* Kommunikation */
async function get(u,ms){const t=performance.now();const r=await fetch(u,{cache:'no-store',signal:AbortSignal.timeout(ms||2500)});const j=await r.json();lat=Math.round(performance.now()-t);lastOk=Date.now();return j;}
/* Der Giga hat nur 4 Netzwerkplaetze und weist manchmal kurz ab: dann nochmal, statt gleich zu meckern */
const nochmal=async(f,n=4)=>{for(let i=1;;i++)try{return await f();}catch(e){if(i>=n)throw e;await new Promise(r=>setTimeout(r,150*i));}};
/* folge: Antworten, die vor einem Befehl losgeschickt wurden, sind veraltet und werden verworfen */
let folge=0,offen=0;
async function poll(){if(polling||offen)return;polling=true;const f=folge;try{const s=await get('/status');if(f===folge)render(s);}catch(e){}polling=false;}
const QB={a:'qb_a',s:'qb_s',l:'qb_l',x:'qb_x'};
async function cmd(c){
  if(navigator.vibrate)navigator.vibrate(8);
  const b=QB[c]&&$(QB[c]);if(b){b.classList.remove('done');b.classList.add('busy');}
  folge++;offen++;const war=P1.S&&P1.S.ampel==='r',alt=P1.S;
  if(c==='q'&&alt){   /* Quittieren wirkt sofort in der Anzeige; der Giga bestaetigt gleich danach */
    render({...alt,ampel:alt.ampel==='r'?'g':alt.ampel,notaus:false,stau:false,mstoer:false,mh:'',grund:'',ota:/^Update l/.test(alt.ota||'')?alt.ota:'',m5:alt.m5==='verloren'?'getrennt':alt.m5});}
  try{const n=Math.random().toString(36).slice(2,10),s=await nochmal(()=>get('/cmd?c='+c+'&n='+n,c==='v'?9000:3000));folge++;offen--;render(s);
    if(c==='q'){if(s.ampel==='r')toast('Noch aktiv: '+(s.grund||'Fehler'));else if(war)slam('Alles klar','Alle Fehler quittiert','ok',1900);else toast('Keine Störung aktiv');}
    if(c==='j'&&!s.weihnacht&&!s.lied)toast('Erst ein Lied hochladen');
    if(b){b.classList.remove('busy');b.classList.add('done');setTimeout(()=>b.classList.remove('done'),700);}
    if(c==='x')toast('Alle Motoren aus');
    if(c==='v'&&s.sp){const [d,u]=s.sp,m=u>=400&&u<=2600?'Signal an D'+d+' ist da ('+u+' µs). Steht der Servo trotzdem: Strom oder Servo prüfen':'Kein Servo-Signal an D'+d+' ('+(u===0?'dauernd LOW':u===-1?'dauernd HIGH':u+' µs')+')';log(m);toast(m,9000);}
  }catch(e){folge++;offen--;if(c==='q'&&alt)render(alt);if(b)b.classList.remove('busy');toast(c==='q'?'Nicht quittiert: Giga nicht erreichbar':'Giga nicht erreichbar');}
}
P1.cmd=cmd;
document.querySelectorAll('button[data-c]').forEach(el=>el.addEventListener('click',()=>cmd(el.dataset.c)));
/* Weichen: Ziel antippen statt blind umschalten */
document.querySelectorAll('.seg').forEach(g=>g.addEventListener('click',e=>{const b=e.target.closest('button');if(b&&P1.S&&P1.S[g.dataset.f]!==+b.dataset.v)cmd(g.dataset.c);}));
function view(v){P1.view=v;$('follow').classList.toggle('on',v==='f');}
$('follow').onclick=()=>view(P1.view==='f'?'o':'f');

/* Tabs */
function tab(t){
  TAB=t;document.querySelectorAll('.tab').forEach(e=>e.classList.toggle('on',e.id==='t_'+t));
  document.querySelectorAll('#tabs button').forEach(b=>b.classList.toggle('on',b.dataset.t===t));
  if(t==='sys'){sSize();sDraw(performance.now());}
  if(t==='cfg')cfgLoad();
  if(innerWidth<980&&t!=='home')$('pane').scrollIntoView({behavior:'smooth'});
}
$('tabs').onclick=e=>{const b=e.target.closest('button');if(b)tab(b.dataset.t);};
document.querySelectorAll('[data-go]').forEach(r=>r.onclick=()=>tab(r.dataset.go));

/* ---------- Einstellen: jeder Aktor mit Reglern und Test ---------- */
const pct=v=>Math.round(v/2.55)+' %',ms=v=>v+' ms',deg=v=>v+'°',sec=v=>(v/1000).toFixed(1)+' s';
const ACT=[
 {t:'Kettenaufzug',d:'XS-Motor an M2',test:['a','Start / Stopp'],p:[
   ['aufzug_pwm','Geschwindigkeit',0,255,5,pct],['aufzug_umk','Richtung umkehren']]},
 {t:'Weiche 1',d:'Flexschiene · XS-Motor an M3',test:['w','Umschalten'],p:[
   ['weiche_pwm','Kraft',0,255,5,pct],['weiche_ms','Stellweg (Fahrzeit bis Anschlag)',20,2000,10,ms],['weiche_umk','Richtung umkehren']]},
 {t:'Weiche 2',d:'Weichenhebel · XS-Motor an M4',test:['h','Umschalten'],p:[
   ['hebel_pwm','Kraft',0,255,5,pct],['hebel_ms','Stellweg (Fahrzeit bis Anschlag)',20,2000,10,ms],['hebel_umk','Richtung umkehren']]},
 {t:'Stoppstelle',d:'Servo an SERVO 1 (D2)',test:['s','Freigeben'],extra:['v','Servo-Test'],arc:1,p:[
   ['stopp_zu','Winkel geschlossen',0,180,1,deg],['stopp_auf','Winkel offen',0,180,1,deg],
   ['stopp_ms','Offen für',30,1500,10,ms],['stopp_tempo','Tempo',0,30,1,v=>v?v*100+' °/s':'maximal'],
   ['servo_an_2','Servo steckt an SERVO 2 statt SERVO 1 (vorher das Baum-Relais dort abziehen)'],
   ['stopp_auto','Automatisch freigeben, wenn der Aufzug läuft'],['stopp_takt','Abstand der Freigaben',1000,30000,500,sec],
   ['sensor_an','Automatik gibt nur frei, wenn der Sensor eine Kugel meldet'],['sensor_typ','Erschütterungssensor (Shock) statt Reflexsensor'],
   ['sensor_empf','Shock: Empfindlichkeit',1,10,1,v=>v===10?'10 · maximal':v+''],['sensor_sperr','Shock: Mindestabstand zwischen zwei Kugeln',10,2000,10,ms],['sensor_inv','Reflex: Signal umkehren'],
   ['stopp_nach','Reflex: nach dem Durchrollen noch offen',0,1000,10,ms]]},
 {t:'Lichtschranke',d:'DOUT an IN A7 · zählt Murmeln',test:['k','Neu einlernen'],extra:['z','Zähler auf 0'],p:[
   ['ls_filter','Störfilter (Pegel muss so lange stabil sein)',0,20,1,v=>v?v+' ms':'aus'],['ls_sperr','Mindestabstand zwischen zwei Murmeln',0,500,5,ms]]},
 {t:'Zeitmessung',d:'Shock oben A6 → Shock unten A8 · Lichtschranke A7 → Shock unten A8',test:['q','Alle quittieren'],p:[
   ['mess_s','Murmel muss unten ankommen innerhalb',5,300,5,v=>v+' s'],
   ['strecke1','Bahnlänge Shock oben → Shock unten',0,10000,10,v=>v?(v/10).toFixed(0)+' cm':'nicht eingetragen'],
   ['strecke2','Bahnlänge Lichtschranke → Shock unten',0,10000,10,v=>v?(v/10).toFixed(0)+' cm':'nicht eingetragen'],
   ['s2_empf','Shock unten: Empfindlichkeit',1,10,1,v=>v===10?'10 · maximal':v+''],
   ['s2_sperr','Shock unten: Mindestabstand zwischen zwei Murmeln',10,3000,10,ms]]},
 {t:'Lautsprecher',d:'P15 über 470 Ω oder lauter an M6 über 100 Ω',test:['j','An / Aus'],p:[['laut','Lautstärke',0,100,5,v=>v+' %'],['boost','Verstärkung (lauter, etwas verzerrter)',1,10,1,v=>v===1?'aus':v+'×']]},
 {t:'Licht',d:'Rainbow-LEDs an M1',test:['l','An / Aus'],p:[['led_blink','Status als Blinkcode zeigen']]},
 {t:'Überwachung',d:'Störungen und M5Stack-Verbindung',test:['x','Not-Aus'],p:[['stau_s','Kugelstau melden nach',0,300,5,v=>v?v+' s ohne Kugel':'aus'],['m5_waechter','Anlage stoppen, wenn das M5Stack nicht mehr antwortet']]}
];
let CFG={};
function cfgBuild(){
  const L=$('cfg_l');L.innerHTML='';
  ACT.forEach(a=>{
    const el=document.createElement('section');el.className='card act';
    el.innerHTML='<header><div><b></b><small></small></div><span style="display:flex;gap:6px"></span></header>';
    el.querySelector('b').textContent=a.t;el.querySelector('small').textContent=a.d;
    const bs=el.querySelector('header span');
    if(a.extra){const b=document.createElement('button');b.className='sec';b.textContent=a.extra[1];b.onclick=()=>cmd(a.extra[0]);bs.append(b);}
    {const b=document.createElement('button');b.textContent=a.test[1];b.onclick=()=>cmd(a.test[0]);bs.append(b);}
    if(a.arc){const c=document.createElement('canvas');c.className='arc';c.id='arc';el.append(c);}
    a.p.forEach(([k,n,mi,ma,st,f])=>{
      if(mi===undefined){
        const r=document.createElement('div');r.className='tg';r.innerHTML='<span></span><button class="sw"></button>';
        r.firstChild.textContent=n;const b=r.lastChild;b.dataset.k=k;b.setAttribute('aria-label',n);
        b.onclick=()=>cfgSet(k,b.classList.contains('on')?0:1);el.append(r);return;}
      const r=document.createElement('div');r.className='rng';
      r.innerHTML='<label><span></span><output></output></label><input type="range">';
      r.querySelector('span').textContent=n;const i=r.querySelector('input'),o=r.querySelector('output');
      Object.assign(i,{min:mi,max:ma,step:st});i.dataset.k=k;i._o=o;
      i._show=()=>{o.textContent=f(+i.value);i.style.setProperty('--p',((i.value-mi)/(ma-mi)*100)+'%');if(a.arc)arcDraw();};
      i.oninput=i._show;i.onchange=()=>cfgSet(k,+i.value);el.append(r);
    });
    L.append(el);
  });
}
function cfgFill(j){
  for(const k in j)if(Array.isArray(j[k]))CFG[k]=j[k][0];
  if(P1.volSet)P1.volSet(CFG.laut);if(P1.empSet)P1.empSet(CFG.sensor_empf);
  if(CFG.stopp_takt)TAKT=CFG.stopp_takt;
  let chg=0;
  document.querySelectorAll('#cfg_l [data-k]').forEach(e=>{const v=j[e.dataset.k];if(!v)return;const c=v[0]!==v[1];chg+=c;
    if(e.tagName==='INPUT'){if(document.activeElement!==e)e.value=v[0];e._show();e._o.classList.toggle('chg',c);}
    else e.classList.toggle('on',!!v[0]);});
  $('cfg_s').textContent=(j.gespeichert?'Änderungen gelten sofort und bleiben auf dem Giga gespeichert.':'Achtung: Speicher nicht verfügbar, Werte gelten nur bis zum Neustart.')+(chg?' '+chg+' Wert'+(chg>1?'e':'')+' geändert (●).':'');
}
async function cfgGet(q,quiet){try{cfgFill(await nochmal(()=>get('/einst'+q,3000)));return true;}catch(e){if(!quiet)toast('Giga nicht erreichbar');return false;}}
function cfgLoad(){if(!$('cfg_l').children.length)cfgBuild();cfgGet('');}
async function cfgSet(k,v){if(await cfgGet('?k='+k+'&v='+v)&&navigator.vibrate)navigator.vibrate(6);}
$('cfg_r').onclick=async()=>{if(await cfgGet('?reset=1'))toast('Startwerte wiederhergestellt');};
/* Servo-Winkel als Bogen */
function arcDraw(){
  const c=$('arc');if(!c)return;const d=DPR(),w=c.clientWidth,h=c.clientHeight;if(!w)return;c.width=w*d;c.height=h*d;const g=c.getContext('2d');g.scale(d,d);
  const val=k=>{const e=document.querySelector('#cfg_l input[data-k="'+k+'"]');return e?+e.value:0;};
  const cx=w/2,cy=h-8,R=Math.min(h-22,w/2-30),A=x=>Math.PI+x/180*Math.PI;
  g.lineWidth=2;g.strokeStyle='rgba(255,255,255,.1)';g.beginPath();g.arc(cx,cy,R,Math.PI,2*Math.PI);g.stroke();
  const z=val('stopp_zu'),o=val('stopp_auf');
  g.strokeStyle='rgba(255,143,179,.35)';g.lineWidth=6;g.beginPath();g.arc(cx,cy,R,A(Math.min(z,o)),A(Math.max(z,o)));g.stroke();
  [[z,'#c3b9e2','zu'],[o,'#ff8fb3','auf']].forEach(([v,col,n])=>{
    const x=Math.cos(A(v)),y=Math.sin(A(v));
    g.strokeStyle=col;g.lineWidth=4;g.lineCap='round';g.beginPath();g.moveTo(cx,cy);g.lineTo(cx+x*R,cy+y*R);g.stroke();
    g.fillStyle=col;g.font='600 11px '+MONO;g.textAlign='center';g.fillText(n,cx+x*(R+14),cy+y*(R+14)+4);});
  g.fillStyle='#fff';g.beginPath();g.arc(cx,cy,5,0,7);g.fill();
}
addEventListener('keydown',e=>{
  if(e.target.tagName==='INPUT'||e.metaKey||e.ctrlKey||e.altKey||e.repeat)return;
  const k=e.key.toLowerCase();
  if(k===' '){e.preventDefault();cmd('a');}
  else if(k==='escape')tab('home');
  else if(k==='f')view(P1.view==='f'?'o':'f');
  else if(k==='e')tab('cfg');
  else if('123'.includes(k)&&k.length===1)tab(['home','cfg','sys'][+k-1]);
  else if(k==='b'){if(P1.aufbau)P1.aufbau();}
  else if(k.length===1&&'awhslxq'.includes(k))cmd(k);
});
$('lamp').onclick=async e=>{const b=e.target.closest('button');if(!b)return;try{render(await get('/lampe?f='+b.dataset.f));}catch(x){toast('Giga nicht erreichbar');}};
$('ghbtn').onclick=async()=>{toast('Update von GitHub gestartet');log('Update von GitHub angefordert');try{await fetch('/github',{cache:'no-store'});}catch(e){}};
$('urlbtn').onclick=async()=>{const u=$('url').value.trim();if(!u)return;toast('Update gestartet');log('Update von '+u);try{await fetch('/update?url='+encodeURIComponent(u));}catch(e){}};
$('url').value='%OTA_URL%';

/* ---------- Lied hochladen: MP3 im Browser in 8 kHz / 8 Bit / mono umwandeln, in Stuecken zum Giga ---------- */
$('up_b').onclick=()=>$('up_f').click();
$('up_d').onclick=async()=>{try{await fetch('/lied?loeschen=1',{cache:'no-store'});toast('Lied gelöscht');poll();}catch(e){toast('Giga nicht erreichbar');}};
$('up_f').onchange=async e=>{
  const f=e.target.files[0];e.target.value='';if(!f)return;
  const say=t=>$('xm_s').textContent=t,P=$('up_p');UPL=true;P.classList.add('on');P.firstChild.style.width='0';
  try{
    say('Wandle um …');
    const ac=new (window.AudioContext||window.webkitAudioContext)();
    const src=await ac.decodeAudioData(await f.arrayBuffer());ac.close();
    const n=Math.floor(src.duration*8000),oc=new OfflineAudioContext(1,n,8000);
    const bs=oc.createBufferSource();bs.buffer=src;bs.connect(oc.destination);bs.start();
    const pcm=(await oc.startRendering()).getChannelData(0);
    let pk=0;for(let i=0;i<pcm.length;i++)pk=Math.max(pk,Math.abs(pcm[i]));const g=pk>0?.98/pk:1;
    const u8=new Uint8Array(pcm.length);for(let i=0;i<pcm.length;i++)u8[i]=Math.max(0,Math.min(255,Math.round(128+pcm[i]*g*127)));
    const CH=16384;
    for(let off=0;off<u8.length;off+=CH){
      let ok=false;
      for(let t=0;t<3&&!ok;t++){try{const r=await fetch('/lied?off='+off,{method:'POST',body:u8.subarray(off,off+CH),cache:'no-store'});ok=r.ok;}catch(x){}}
      if(!ok)throw new Error('Upload abgebrochen');
      const pr=Math.min(1,(off+CH)/u8.length);P.firstChild.style.width=(pr*100)+'%';say('Lade auf den Giga … '+Math.round(pr*100)+' %');
    }
    toast('Lied ist auf dem Giga');
  }catch(x){toast(x.message||'Umwandeln fehlgeschlagen');}
  UPL=false;P.classList.remove('on');poll();
};

/* Lautstaerke direkt auf der Karte: waehrend des Ziehens alle 150 ms senden */
{const i=$('vol'),o=$('vol_o');let tm=0,last=-1;
 const show=()=>{o.textContent=i.value+' %';i.style.setProperty('--p',i.value+'%');};
 const send=()=>{if(+i.value!==last){last=+i.value;fetch('/einst?k=laut&v='+last,{cache:'no-store'}).catch(()=>{});}};
 i.oninput=()=>{show();if(!tm)tm=setTimeout(()=>{tm=0;send();},150);};
 i.onchange=()=>{show();send();};
 P1.volSet=v=>{if(document.activeElement!==i&&v!==undefined){i.value=v;last=v;show();}};}
/* Empfindlichkeit direkt auf der Sensorkarte */
{const i=$('emp'),o=$('emp_o');let tm=0,last=-1;
 const show=()=>{o.textContent=i.value==10?'10 · maximal':i.value;i.style.setProperty('--p',((i.value-1)/9*100)+'%');};
 const send=()=>{if(+i.value!==last){last=+i.value;fetch('/einst?k=sensor_empf&v='+last,{cache:'no-store'}).catch(()=>{});}};
 i.oninput=()=>{show();if(!tm)tm=setTimeout(()=>{tm=0;send();},150);};i.onchange=()=>{show();send();};
 P1.empSet=v=>{if(document.activeElement!==i&&v!==undefined){i.value=v;last=v;show();}};}
/* ---------- Schnee ---------- */
(()=>{
  const c=$('snow'),g=c.getContext('2d');let W=0,H=0,F=[];
  const size=()=>{const d=DPR();W=innerWidth;H=innerHeight;c.width=W*d;c.height=H*d;g.setTransform(d,0,0,d,0,0);
    F=Array.from({length:Math.round(W*H/9000)},()=>({x:Math.random()*W,y:Math.random()*H,r:.8+Math.random()*2.6,v:.3+Math.random()*1.1,p:Math.random()*6.28}));};
  addEventListener('resize',size);size();
  let t0=performance.now();
  (function fr(now){const dt=Math.min(.05,(now-t0)/1000)*60;t0=now;
    if(B.classList.contains('xmas')){g.clearRect(0,0,W,H);g.fillStyle='rgba(255,255,255,.85)';
      for(const f of F){f.p+=.02*dt;f.y+=f.v*dt*(.6+f.r*.25);f.x+=Math.sin(f.p)*.4*dt;if(f.y>H+4){f.y=-4;f.x=Math.random()*W;}
        g.globalAlpha=.35+f.r/4;g.beginPath();g.arc(f.x,f.y,f.r,0,7);g.fill();}g.globalAlpha=1;}
    requestAnimationFrame(fr);})(t0);
})();

cfgGet('',true);   /* Takt der Stoppstelle fuer den Countdown */
/* Sensor-Verlauf der letzten 20 s */
(()=>{const c=$('sen_t'),g=c.getContext('2d'),WIN=20000;
  (function fr(){const d=DPR(),w=c.clientWidth,h=c.clientHeight;if(w){if(c.width!==w*d){c.width=w*d;c.height=h*d;}
    const now=performance.now();while(SEN.length>2&&now-SEN[1][0]>WIN)SEN.shift();
    g.setTransform(d,0,0,d,0,0);g.clearRect(0,0,w,h);g.fillStyle='rgba(255,255,255,.05)';g.fillRect(0,h-6,w,2);
    g.fillStyle='#72ead5';
    const X=t=>w*(1-(now-t)/WIN);   /* zusammenhaengende "Kugel"-Abschnitte als ein Balken */
    for(let i=0;i<SEN.length;i++){if(!SEN[i][1]||(i&&SEN[i-1][1]))continue;let j=i;while(j+1<SEN.length&&SEN[j+1][1])j++;
      const x0=Math.max(0,X(SEN[i][0])),x1=j+1<SEN.length?X(SEN[j+1][0]):w;g.beginPath();g.roundRect(x0,4,Math.max(3,x1-x0),h-12,4);g.fill();}
    g.fillStyle='#9086b4';g.font='10px '+MONO;g.fillText('−20 s',0,h);g.textAlign='right';g.fillText('jetzt',w,h);g.textAlign='left';}
    requestAnimationFrame(fr);})();
})();

poll();setInterval(poll,300);   /* ~3x pro Sekunde: Sensor wirkt live */
})();
</script>

<script>
/* ===================== Claude: Sprachauftraege live mitlesen =====================
   Fragt direkt den Sprach-Server (nicht den Giga) nach dem neuesten Auftrag. Laeuft einer,
   erscheint das Claude-Symbol; ein Tipp darauf oeffnet den Chat mit Frage, Zwischenschritten und Antwort. */
(()=>{
const SRV='https://minime.love66.app/p1',$=id=>document.getElementById(id);
const btn=$('cl'),win=$('clw'),list=$('cll'),st=$('clst');
const JOBS={},ORD=[];let cur='',offen=false,zeigBis=0;
const TXT={hoert:'hört zu …',denkt:'denkt nach …',fertig:'fertig',fehler:'Fehler'};
const UE={laeuft:['','Wird übernommen …'],ok:[' ok','✓ Übernommen'],fehler:[' err','✗ Nicht übernommen'],verworfen:['','Verworfen']};
let warte='';   /* Version, auf die nach dem Übernehmen gewartet wird */
setInterval(()=>{if(warte&&P1.S&&P1.S.version===warte){warte='';P1.slam('Neue Version läuft','Deine Änderung ist jetzt auf dem Giga','ok',4500);}},1000);
const lauf=j=>!!j&&(j.status==='hoert'||j.status==='denkt');
const el=(c,t)=>{const d=document.createElement('div');d.className=c;d.textContent=t;return d;};
function malen(){
  if(!ORD.length)return;
  const unten=list.scrollHeight-list.scrollTop-list.clientHeight<40;
  list.textContent='';
  for(const id of ORD){const j=JOBS[id];
    if(j.frage)list.append(el('q',j.frage));
    for(const s of j.schritte)list.append(el('s',s));
    if(j.antwort)list.append(el('a'+(j.status==='fehler'?' err':''),j.antwort));
    else if(lauf(j))list.append(el('s',TXT[j.status]));
    if(j.aenderung)list.append(el('c','Änderung: '+j.aenderung+' · am Panel C = übernehmen, A = verwerfen'));
    const u=UE[j.uebernahme];if(u)list.append(el('c'+u[0],u[1]+(j.uetext?' · '+j.uetext:'')));}
  if(unten)list.scrollTop=list.scrollHeight;
}
function anzeigen(){
  const j=JOBS[cur],r=lauf(j);
  btn.classList.toggle('run',r);
  btn.classList.toggle('show',offen||r||Date.now()<zeigBis);
  st.textContent=j?(TXT[j.status]||j.status):'';
}
async function holen(id){
  const j=JOBS[id];
  try{const r=await fetch(SRV+'/job/'+id+'?ab='+j.schritte.length,{cache:'no-store'});if(!r.ok)return;const d=await r.json();
    const war=lauf(j);
    j.status=d.status;j.frage=d.frage;j.schritte.push(...d.schritte);j.antwort=d.antwort;j.aenderung=d.aenderung;
    const vor=j.uebernahme;j.uebernahme=d.uebernahme||'';j.uetext=d.uetext||'';
    if(vor!==undefined&&vor!==j.uebernahme){zeigBis=Date.now()+120000;
      if(j.uebernahme==='ok'){warte=d.commit||'';P1.slam('Übernommen',j.uetext,'ok',4500);}
      else if(j.uebernahme==='fehler')P1.slam('Nicht übernommen',j.uetext,'',4500);
      else if(j.uebernahme==='verworfen')P1.slam('Verworfen','Die Änderung wurde gelöscht','ok',2200);}
    if(war&&!lauf(j)){zeigBis=Date.now()+120000;if(!offen)btn.classList.add('neu');}
    malen();}catch(x){}
}
async function poll(){
  try{const r=await fetch(SRV+'/aktuell',{cache:'no-store'});if(r.ok){const d=await r.json();
    if(d.id&&!JOBS[d.id]&&(lauf(d)||d.alter<120)){
      JOBS[d.id]={status:d.status,frage:'',schritte:[],antwort:'',aenderung:''};ORD.push(d.id);
      while(ORD.length>10)delete JOBS[ORD.shift()];
      cur=d.id;if(!lauf(d))zeigBis=Date.now()+(120-d.alter)*1000;}}}catch(x){}
  if(cur&&JOBS[cur]&&(lauf(JOBS[cur])||!JOBS[cur].antwort||JOBS[cur].aenderung||JOBS[cur].uebernahme==='laeuft'))await holen(cur);
  anzeigen();
  setTimeout(poll,lauf(JOBS[cur])||offen?1000:2500);
}
btn.onclick=()=>{offen=!offen;win.classList.toggle('show',offen);btn.classList.remove('neu');if(offen){malen();list.scrollTop=list.scrollHeight;}anzeigen();};
$('clx').onclick=()=>{offen=false;win.classList.remove('show');anzeigen();};
poll();
})();
</script>
<script type="module">
/* ===================== 3D-Modell Parcours 1 (Blender-Nachbau v3, modell/parcours1.glb) =====================
   Das Modell kommt von GitHub Pages (in der Vorschau vom eigenen Rechner), nicht vom Giga. Jedes Teil traegt seinen
   Bauschritt (s), sein Bahnsegment (k) und den Ast hinter einer Weiche (b). Masse in mm, Blender: z oben, y nach hinten. */
const frame=document.getElementById('load');
let THREE,A3={};
try{
  THREE=await import('three');
  for(const m of await Promise.all(['environments/RoomEnvironment','postprocessing/EffectComposer','postprocessing/RenderPass','postprocessing/UnrealBloomPass',
    'postprocessing/OutputPass','loaders/GLTFLoader','loaders/DRACOLoader','utils/BufferGeometryUtils'].map(n=>import('three/addons/'+n+'.js'))))Object.assign(A3,m);
}catch(e){frame.innerHTML='Die 3D-Ansicht braucht Internet.<br>Alle Schalter funktionieren trotzdem.';throw e;}
const PAGES='https://jabstractclass.github.io/parcours1-giga/modell.glb';
const loader=new A3.GLTFLoader().setDRACOLoader(new A3.DRACOLoader().setDecoderPath('https://cdn.jsdelivr.net/npm/three@0.160.0/examples/jsm/libs/draco/gltf/'));
const lade=u=>loader.loadAsync(u,e=>{if(e.total)frame.textContent='Lade 3D-Modell … '+Math.round(e.loaded/e.total*100)+' %';});
let gltf;
try{gltf=/^(localhost|127\.)/.test(location.hostname)?await lade('/modell.glb').catch(()=>lade(PAGES)):await lade(PAGES);}
catch(e){frame.innerHTML='3D-Modell nicht erreichbar.<br>Alle Schalter funktionieren trotzdem.';throw e;}

const P1=window.P1,canvas=document.getElementById('gl'),stage=document.getElementById('stage'),$=id=>document.getElementById(id);
const RUHIG=matchMedia('(prefers-reduced-motion:reduce)').matches;
const R=new THREE.WebGLRenderer({canvas,antialias:true,powerPreference:'high-performance'});
R.setPixelRatio(Math.min(devicePixelRatio,2));R.shadowMap.enabled=true;R.shadowMap.type=THREE.PCFSoftShadowMap;
R.toneMapping=THREE.ACESFilmicToneMapping;R.outputColorSpace=THREE.SRGBColorSpace;
const scene=new THREE.Scene();
scene.environment=new THREE.PMREMGenerator(R).fromScene(new A3.RoomEnvironment(),.04).texture;
const cam=new THREE.PerspectiveCamera(30,1,.1,300);
const composer=new A3.EffectComposer(R);composer.addPass(new A3.RenderPass(scene,cam));
const bloom=new A3.UnrealBloomPass(new THREE.Vector2(1,1),.35,.5,.9);composer.addPass(bloom);composer.addPass(new A3.OutputPass());
const clamp=(x,a,b)=>Math.min(b,Math.max(a,x)),glatt=x=>x*x*(3-2*x),V=(x,y,z)=>new THREE.Vector3(x,y,z);

/* ---------- Licht: tiefe warme Sonne, magenta Gegenlicht ---------- */
const sun=new THREE.DirectionalLight(0xffe2bd,3);sun.position.set(11,20,16);sun.castShadow=true;sun.shadow.mapSize.set(2048,2048);
Object.assign(sun.shadow.camera,{left:-9,right:9,top:16,bottom:-5,near:1,far:60});sun.shadow.bias=-.0004;sun.shadow.normalBias=.02;scene.add(sun);
const rim=new THREE.DirectionalLight(0xff4fa8,2.4);rim.position.set(-12,7,-14);scene.add(rim);
const rim2=new THREE.DirectionalLight(0x5f6bff,1.3);rim2.position.set(14,9,-10);scene.add(rim2);

/* ---------- Himmel: Sonnenuntergang mit eigener Silhouette (Palmen, Haeuser), Fehler faerben ihn rot ---------- */
function silhouette(){
  const c=document.createElement('canvas');c.width=2048;c.height=512;const g=c.getContext('2d');let z=7;const rnd=()=>(z=(z*16807)%2147483647)/2147483647;
  g.fillStyle='rgba(255,0,0,1)';                                    /* rot = ferne Haeuser */
  for(let x=0;x<2048;){const w=26+rnd()*58,f=Math.exp(-Math.pow((x-1250)/420,2)),h=34+rnd()*60+f*150*rnd();g.fillRect(x,512-h,Math.min(w,2048-x),h);if(rnd()>.72)g.fillRect(x+w/2-1.5,512-h-26,3,26);x+=w+(rnd()>.6?rnd()*26:0);}
  const palme=(x,h,s)=>{                                            /* gruen = nahe Palmen */
    const lean=(rnd()-.5)*70*s,tx=x+lean,ty=512-h;g.strokeStyle=g.fillStyle='rgba(0,255,0,1)';g.lineCap='round';
    for(let i=0;i<14;i++){const u=i/14,v=(i+1)/14,q=t=>[x+lean*t*t,512-h*t];g.lineWidth=(11-6*u)*s;g.beginPath();g.moveTo(...q(u));g.lineTo(...q(v));g.stroke();}
    for(let i=0;i<11;i++){const a=-Math.PI*(i/10)+(rnd()-.5)*.2,L=(82+rnd()*34)*s,ex=tx+Math.cos(a)*L,ey=ty+Math.sin(a)*L*.55+L*.34,mx=tx+Math.cos(a)*L*.55,my=ty+Math.sin(a)*L*.8-8*s;
      g.lineWidth=2.4*s;g.beginPath();g.moveTo(tx,ty);g.quadraticCurveTo(mx,my,ex,ey);g.stroke();
      for(let k=2;k<13;k++){const t=k/13,px=(1-t)*(1-t)*tx+2*t*(1-t)*mx+t*t*ex,py=(1-t)*(1-t)*ty+2*t*(1-t)*my+t*t*ey,l=(1-Math.abs(t-.45))*27*s;g.lineWidth=2.6*s;g.beginPath();g.moveTo(px,py);g.lineTo(px+Math.cos(a)*l*.35,py+l);g.stroke();}}};
  [[90,300,1],[190,220,.8],[430,350,1.15],[700,210,.75],[930,280,.95],[1500,330,1.1],[1600,235,.8],[1830,290,1]].forEach(p=>palme(...p));
  const t=new THREE.CanvasTexture(c);t.wrapS=THREE.RepeatWrapping;return t;}
const sky=new THREE.Mesh(new THREE.PlaneGeometry(2,2),new THREE.ShaderMaterial({depthTest:false,depthWrite:false,
  uniforms:{uT:{value:silhouette()},uA:{value:1},uX:{value:0},uSun:{value:0},uErr:{value:0},uZ:{value:0},uH:{value:.34}},
  vertexShader:'varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,1.,1.);}',
  fragmentShader:`varying vec2 v;uniform sampler2D uT;uniform float uA,uX,uSun,uErr,uZ,uH;
  vec3 c(float r,float g,float b){return pow(vec3(r,g,b)/255.,vec3(2.2));}
  void main(){
    float h=(v.y-uH)/(1.-uH);vec3 k=mix(c(254.,140.,72.),c(254.,103.,137.),smoothstep(0.,.17,h));
    k=mix(k,c(222.,58.,160.),smoothstep(.12,.36,h));k=mix(k,c(118.,52.,178.),smoothstep(.3,.62,h));k=mix(k,c(34.,40.,120.),smoothstep(.56,1.05,h));
    vec3 n=mix(c(74.,34.,112.),c(16.,15.,44.),smoothstep(0.,.8,h));k=mix(n,k*.8,uSun);
    vec2 p=vec2((v.x-.5)*uA,v.y-(uH-.16+uSun*.33));float d=length(p),s=smoothstep(.172,.168,d);
    k+=c(255.,120.,90.)*.55*uSun*exp(-d*4.2);k=mix(k,mix(c(255.,196.,84.),c(255.,120.,120.),smoothstep(.12,-.16,p.y))*1.15,s*uSun);
    float w=sin(v.x*uA*7.+uZ*.05)*.5+.5;k=mix(k,k*1.35,smoothstep(.02,.0,abs(h-.32-.05*w))*.35*uSun);
    vec2 a=vec2(v.x*uA*.36+uX*.35,(v.y-uH)*1.75),b=vec2(v.x*uA*.36+uX,(v.y-uH+.05)*1.5);
    float t1=texture2D(uT,a).r*step(0.,a.y)*step(a.y,1.),t2=texture2D(uT,b).g*step(0.,b.y)*step(b.y,1.);
    k=mix(k,mix(c(26.,14.,54.),c(120.,42.,118.),uSun*.75),t1*.9);k=mix(k,c(20.,6.,38.),t2);
    if(v.y<uH){float q=(uH-v.y)/uH;k=mix(mix(c(30.,14.,56.),c(150.,48.,118.),uSun),c(12.,13.,27.),smoothstep(0.,.55,q));}
    float l=dot(k,vec3(.3,.5,.2));k=mix(k,vec3(l*1.5+.02,l*.16,l*.2),uErr*.85);
    gl_FragColor=vec4(k,1.);}`}));
sky.frustumCulled=false;sky.renderOrder=-10;scene.add(sky);

/* ---------- Masse und Bahn ---------- */
const MM=1/60,OBEN=870*MM;
const W=(x,y,z)=>V((x-186)*MM,(z-6)*MM,(129-y)*MM);
const welt=new THREE.Group();welt.scale.setScalar(MM);welt.position.set(-186*MM,-6*MM,129*MM);welt.updateMatrixWorld(true);scene.add(welt);
const DAT=JSON.parse(gltf.scene.userData.bahn),ROH=DAT.seg;
/* Punkte in mm -> gleichmaessig abgetastete Kurve */
function kurve(p){const c=new THREE.CatmullRomCurve3(p.map(q=>V(...q)),false,'centripetal');return c.getSpacedPoints(Math.max(6,Math.round(c.getLength()/3)));}
const TRO=[190,12,370],TRU=[186,10,192],LOOP=[196,604];
/* Kugel kreist im Trichter nach innen und faellt durchs Loch */
function strudel(F,von){const o=[],a0=Math.atan2(von[1]-F[1],von[0]-F[0]);
  for(let i=0;i<=70;i++){const u=i/70,r=37-31*Math.pow(u,.85),a=a0+u*Math.PI*5;o.push(V(F[0]+Math.cos(a)*r,F[1]+Math.sin(a)*r,F[2]-14-(42-r)/33*28));}
  o.push(V(F[0],F[1],F[2]-62));return o;}
/* art: r = Schiene (Kugel liegt oben drauf), f = frei (Schlauch, Trichter, Fall), l = Looping */
const N=n=>['r',kurve(ROH[n])],E=(...p)=>['r',p.map(q=>V(...q))],letzte=n=>ROH[n][ROH[n].length-1];
const WEGE={
  lift:[['f',kurve([[186,206,16],[186,224,22],[186,230,40],[186,230,400],[186,230,838],[186,218,858],[186,203,864],[186,186,858],[186,176,838],[186,168,800]])]],
  L:[E([184,160,786]),N('T1L'),N('U90L'),N('92L')],
  L2:[['f',kurve(ROH.S2)],N('rinne_gerade'),['r',kurve([[284,0,407],[284,-24,411],[284,-46,415.5],[283,-26,412],[279,-4,404],[270,6,398]])],N('fallschiene'),N('zu_S1'),['f',kurve(ROH.S1)],N('S1_trichter'),['f',strudel(TRU,letzte('S1_trichter'))]],
  R:[E([188,160,786]),N('T1R'),N('U90R'),N('92R'),['l',kurve(ROH.loop)],N('linie_hinten')],
  w1:[E([148,103,575]),N('linie_links'),E([9,102,563]),N('steil75'),N('65'),N('U64'),N('67'),['f',strudel(TRO,letzte('67'))]],
  w2:[E([148,103,575]),N('zurueck_hinten'),N('U_hinten'),N('steil_links'),['f',strudel(TRO,letzte('steil_links'))]],
  m:[N('W1_zu')],
  h1:[E([189,84,296]),N('W1_links'),['f',strudel(TRU,letzte('W1_links'))]],
  h2:[E([194,86,295]),N('W1_J'),['f',strudel(TRU,letzte('W1_J'))]],
  ret:[N('auffang'),N('zulauf_s'),N('kurve_hinten'),N('zulauf_kette')]};
const SEG={};
for(const k in WEGE){const P=[],A=[];for(const [a,p] of WEGE[k])for(const q of p){if(P.length&&P[P.length-1].distanceTo(q)<.6)continue;P.push(q);A.push(a);}
  const S=[0],Q=[];for(let i=1;i<P.length;i++)S.push(S[i-1]+P[i].distanceTo(P[i-1])*MM);
  P.forEach((p,i)=>{const t=P[Math.min(P.length-1,i+1)].clone().sub(P[Math.max(0,i-1)]).normalize();let n=V(0,0,0);
    if(A[i]==='r'){n.set(0,0,1);n.addScaledVector(t,-t.z).normalize().multiplyScalar(6.5);}
    if(A[i]==='l')n.set(LOOP[0]-p.x,0,LOOP[1]-p.z).normalize().multiplyScalar(6.5);
    Q.push(W(p.x+n.x,p.y+n.y,p.z+n.z));});
  SEG[k]={P:Q,S,len:S[S.length-1]};}
const pos=V(0,0,0);let gefaelle=0;
function ort(k,s){const g=SEG[k];let a=0,b=g.S.length-1;while(b-a>1){const m=a+b>>1;if(g.S[m]<=s)a=m;else b=m;}
  const d=g.S[b]-g.S[a]||1;pos.lerpVectors(g.P[a],g.P[b],clamp((s-g.S[a])/d,0,1));gefaelle=(g.P[a].y-g.P[b].y)/d;return pos;}

/* ---------- Modell einlesen ---------- */
const rosa=new THREE.Color(0xff4f9a),MATS={};
const mat=n=>{if(MATS[n.name])return MATS[n.name];const m=n.clone();m.side=THREE.FrontSide;m.envMapIntensity=.75;
  if(n.name==='ft_gruen')m.color.set(0x2fc43a);if(n.name==='ft_gruen_dk')m.color.set(0x15802a);if(n.name==='ft_rot'){m.color.set(0xd81f1a);}
  if(/^ft_(schwarz|platte)$/.test(n.name)){m.color.set(n.name==='ft_platte'?0x2b2b33:0x232329);m.roughness=.5;}
  return MATS[n.name]=m;};
const teile=[];
gltf.scene.updateMatrixWorld(true);
for(const o of gltf.scene.children.slice()){
  const u=o.userData,g=new THREE.Group(),box=new THREE.Box3();g.matrixAutoUpdate=false;
  o.traverse(x=>{if(!x.isMesh)return;const geo=x.geometry;if(!x.matrixWorld.equals(new THREE.Matrix4()))geo.applyMatrix4(x.matrixWorld);
    geo.computeBoundingBox();box.union(geo.boundingBox);const m=new THREE.Mesh(geo,mat(x.material).clone());m.userData.basis=mat(x.material);m.castShadow=m.receiveShadow=true;m.frustumCulled=false;g.add(m);});
  if(!g.children.length)continue;welt.add(g);
  teile.push({g,s:u.s,k:u.k,b:u.b,c:box.getCenter(V(0,0,0)),h:box.min.y,name:o.name,schiene:!!u.k});}
teile.sort((a,b)=>a.s-b.s||(a.schiene-b.schiene)||a.h-b.h);
/* Schienen und Schlaeuche "zeichnen" sich in Fliessrichtung: jeder Eckpunkt kennt seine Lage u (0..1) auf der Strecke */
for(const t of teile)if(t.schiene){
  const p=kurve(ROH[t.k]).map(q=>[q.x,q.z,-q.y]),n=p.length-1;t.u={value:1};
  for(const m of t.g.children){const a=m.geometry.attributes.position,U=new Float32Array(a.count);
    for(let i=0;i<a.count;i++){const x=a.getX(i),y=a.getY(i),z=a.getZ(i);let bd=1e9,bi=0;for(let j=0;j<=n;j++){const q=p[j],d=(q[0]-x)**2+(q[1]-y)**2+(q[2]-z)**2;if(d<bd){bd=d;bi=j;}}U[i]=bi/n;}
    m.geometry.setAttribute('aU',new THREE.BufferAttribute(U,1));
    m.material.onBeforeCompile=s=>{s.uniforms.uP=t.u;
      s.vertexShader='attribute float aU;varying float vU;\n'+s.vertexShader.replace('#include <begin_vertex>','#include <begin_vertex>\nvU=aU;');
      s.fragmentShader='uniform float uP;varying float vU;\n'+s.fragmentShader.replace('#include <emissivemap_fragment>','#include <emissivemap_fragment>\nif(vU>uP)discard;totalEmissiveRadiance+=vec3(1.,.13,.42)*2.6*smoothstep(uP-.16,uP,vU)*step(uP,1.15);');};
    m.material.customProgramCacheKey=()=>'schiene';}}

/* Nach dem Aufbau: alles, was sich nicht bewegt, je Material zu einem Netz verschmelzen (190 Teile -> ~20) */
const fest=new THREE.Group();fest.visible=false;welt.add(fest);const AST={w1:[],w2:[],h1:[],h2:[]};
{const topf={};
 for(const t of teile)for(const m of t.g.children){const g=new THREE.BufferGeometry();g.setAttribute('position',m.geometry.attributes.position);g.setAttribute('normal',m.geometry.attributes.normal);g.setIndex(m.geometry.index);
   const k=(t.b||'')+'|'+m.userData.basis.name;(topf[k]=topf[k]||{b:t.b,m:m.userData.basis,g:[]}).g.push(g);}
 for(const k in topf){const T=topf[k];let m=T.m;if(T.b){m=m.clone();m.transparent=true;AST[T.b].push(m);}
   const x=new THREE.Mesh(A3.mergeGeometries(T.g),m);x.castShadow=x.receiveShadow=true;fest.add(x);}}

/* ---------- Boden ---------- */
const kreisTex=(()=>{const c=document.createElement('canvas');c.width=c.height=256;const g=c.getContext('2d'),r=g.createRadialGradient(128,128,0,128,128,128);r.addColorStop(0,'#fff');r.addColorStop(.4,'rgba(255,255,255,.55)');r.addColorStop(1,'rgba(255,255,255,0)');g.fillStyle=r;g.fillRect(0,0,256,256);return new THREE.CanvasTexture(c);})();
const boden=new THREE.Mesh(new THREE.CircleGeometry(17,64),new THREE.MeshStandardMaterial({color:0x2a1442,roughness:.6,metalness:.25,map:kreisTex,transparent:true}));
boden.rotation.x=-Math.PI/2;boden.position.y=-.13;boden.receiveShadow=true;scene.add(boden);
const glow=new THREE.Mesh(new THREE.CircleGeometry(9,64),new THREE.MeshBasicMaterial({map:kreisTex,color:0xff4f9a,transparent:true,opacity:0,depthWrite:false,blending:THREE.AdditiveBlending}));glow.rotation.x=-Math.PI/2;glow.position.y=-.115;scene.add(glow);

/* ---------- Bewegte Teile: Kette, Stoppstift, Weichenzungen, LEDs ---------- */
const m4=new THREE.Matrix4(),q4=new THREE.Quaternion(),EINS=V(1,1,1),XA=V(1,0,0);
const KR=19*MM,KY0=W(186,203,40),KY1=W(186,203,838),KH=KY1.y-KY0.y,KB=Math.PI*KR,KL=2*KH+2*KB,GL=351;
const kette=new THREE.InstancedMesh(new THREE.BoxGeometry(8*MM,4.2*MM,3.2*MM),new THREE.MeshStandardMaterial({color:0xd3222b,roughness:.4}),GL);
const mitn=new THREE.InstancedMesh(new THREE.BoxGeometry(14*MM,3*MM,8*MM),MATS.ft_gruen,27);[kette,mitn].forEach(m=>{m.frustumCulled=false;m.castShadow=true;m.count=0;scene.add(m);});
/* hinterer Strang hebt */
function kettePos(d,r){d=((d%KL)+KL)%KL;const z0=KY0.z;
  if(d<KH){pos.set(KY0.x,KY0.y+d,z0-r);return 0;}
  if(d<KH+KB){const a=(d-KH)/KR;pos.set(KY0.x,KY1.y+Math.sin(a)*r,z0-Math.cos(a)*r);return a;}
  if(d<2*KH+KB){pos.set(KY0.x,KY1.y-(d-KH-KB),z0+r);return 0;}
  const a=(d-2*KH-KB)/KR;pos.set(KY0.x,KY0.y-Math.sin(a)*r,z0+Math.cos(a)*r);return a;}
let lauf=0;
function ketteStellen(){for(let i=0;i<GL;i++){const a=kettePos(i*KL/GL+lauf,KR);q4.setFromAxisAngle(XA,a);kette.setMatrixAt(i,m4.compose(pos,q4,EINS));
    if(i%13===0){const b=kettePos(i*KL/GL+lauf,KR+6*MM);q4.setFromAxisAngle(XA,b);mitn.setMatrixAt(i/13,m4.compose(pos,q4,EINS));}}
  kette.instanceMatrix.needsUpdate=mitn.instanceMatrix.needsUpdate=true;}
const ORT={gate:W(349,194,640),w:W(141,102,581),h:W(192,86,303),led:[W(126,129,751),W(246,129,751)],s1:W(358,181,664),kette:W(186,226,430)};
const extra=new THREE.Group();scene.add(extra);extra.visible=false;
const stift=new THREE.Mesh(new THREE.BoxGeometry(3*MM,16*MM,18*MM),new THREE.MeshStandardMaterial({color:0xff2f6d,emissive:0xff2f6d,emissiveIntensity:.5}));stift.position.copy(ORT.gate);extra.add(stift);
function zunge(p){const g=new THREE.Group();g.position.copy(p);const a=new THREE.Mesh(new THREE.BoxGeometry(24*MM,3*MM,4*MM),new THREE.MeshStandardMaterial({color:0xff9fc4,emissive:0xff4f9a,emissiveIntensity:.7}));a.position.x=10*MM;g.add(a);extra.add(g);return g;}
const zW=zunge(ORT.w),zH=zunge(ORT.h);
const ledM=[],ledL=[];ORT.led.forEach(p=>{const m=new THREE.MeshStandardMaterial({color:0xffffff,emissive:0,transparent:true,opacity:.92});ledM.push(m);const w=new THREE.Mesh(new THREE.BoxGeometry(17*MM,17*MM,17*MM),m);w.position.copy(p);extra.add(w);
  const L=new THREE.PointLight(0xffffff,0,9,1.6);L.position.copy(p).add(V(0,.4,0));scene.add(L);ledL.push(L);});
/* unsichtbare Tippflaechen */
const tipp=[];[[ORT.gate,'s',.7],[ORT.w,'w',.6],[ORT.h,'h',.6],[ORT.led[0],'l',.5],[ORT.led[1],'l',.5]].forEach(([p,c,r])=>{const m=new THREE.Mesh(new THREE.SphereGeometry(r,10,8));m.position.copy(p);m.userData.cmd=c;m.updateMatrixWorld();tipp.push(m);});
{const m=new THREE.Mesh(new THREE.BoxGeometry(.7,KH,1.1));m.position.set(KY0.x,KY0.y+KH/2,KY0.z);m.userData.cmd='a';m.updateMatrixWorld();tipp.push(m);}

/* ---------- Kugeln ---------- */
const KU=7.2*MM,LUECKE=13.5*MM,HUB=1.5,G=7,kugeln=[];const stahl=new THREE.MeshStandardMaterial({color:0xe9e9f2,roughness:.12,metalness:1,envMapIntensity:1.6});
const kg=new THREE.SphereGeometry(KU,24,16);
const neu=(seg,s)=>{const m=new THREE.Mesh(kg,stahl);m.castShadow=true;m.visible=false;scene.add(m);kugeln.push({m,seg,s,v:1.5});};
for(let i=0;i<5;i++)neu('lift',1+i*2.7);for(let i=0;i<4;i++)neu('ret',SEG.ret.len-.1-i*LUECKE);neu('w1',3);neu('h1',2);
let links=true;
const weiter=k=>{const S=P1.S;return{lift:links?'L':'R',L:'L2',L2:'ret',R:S&&S.weiche===2?'w2':'w1',w1:'m',w2:'m',m:S&&S.hebel===2?'h2':'h1',h1:'ret',h2:'ret',ret:'lift'}[k];};
function rollen(dt){
  const S=P1.S,an=!!(S&&S.aufzug),offen=!!(S&&S.stopp),by={};kugeln.forEach(o=>(by[o.seg]=by[o.seg]||[]).push(o));
  for(const k in by){const L=by[k].sort((a,b)=>b.s-a.s),len=SEG[k].len;
    L.forEach((o,i)=>{ort(k,o.s);if(k==='lift')o.v=an?HUB:0;else o.v=clamp(o.v+(gefaelle*G-.5*o.v)*dt,.9,5.5);
      let z=o.s+o.v*dt;const v=L[i-1];if(v&&v.seg===k&&z>v.s-LUECKE){z=Math.max(o.s,v.s-LUECKE);if(k!=='lift')o.v=.9;}
      if(z>=len){const n=weiter(k),halt=(k==='L'&&!offen)||(k==='ret'&&!an)||kugeln.some(x=>x!==o&&x.seg===n&&x.s<(n==='lift'?64*MM:LUECKE));
        if(halt){z=len;o.v=.9;}else{o.seg=n;z=Math.min(z-len,.05);if(k==='lift')links=!links;}}
      o.s=z;});}
  kugeln.forEach(o=>{o.m.position.copy(ort(o.seg,o.s));o.m.rotation.x+=o.v*dt*6;});}

/* ---------- Minimap: Draufsicht, dreht mit der Kamera ---------- */
const mm=$('mmap'),mg=mm.getContext('2d'),KART={};for(const k in SEG)if(k!=='lift')KART[k]=SEG[k].P.filter((_,i,a)=>i%4===0||i===a.length-1);
let mmT=0;
function karte(now,aktiv,amp){
  if(now-mmT<40||!mm.clientWidth)return;mmT=now;const d=Math.min(devicePixelRatio,2),w=mm.clientWidth,h=mm.clientHeight;if(mm.width!==w*d||mm.height!==h*d){mm.width=w*d;mm.height=h*d;}
  const f=Math.min(w/10.2,h/6.2),c=Math.cos(orb.az),s=Math.sin(orb.az);mg.setTransform(d,0,0,d,0,0);mg.clearRect(0,0,w,h);mg.translate(w/2,h/2);mg.scale(1,.86);
  const X=p=>[(p.x*c-p.z*s)*f,(p.x*s+p.z*c)*f];
  mg.fillStyle='rgba(255,249,203,.10)';mg.beginPath();[[-3.1,-2.15],[3.1,-2.15],[3.1,2.15],[-3.1,2.15]].forEach(([x,z],i)=>mg[i?'lineTo':'moveTo'](...X({x,z})));mg.closePath();mg.fill();
  mg.lineCap=mg.lineJoin='round';
  const zug=(k,b,col)=>{mg.lineWidth=b;mg.strokeStyle=col;mg.beginPath();KART[k].forEach((p,i)=>mg[i?'lineTo':'moveTo'](...X(p)));mg.stroke();};
  for(const k in KART)zug(k,5.5,'rgba(12,13,27,.55)');for(const k in KART)zug(k,3,'rgba(236,228,255,.62)');
  for(const k of aktiv)zug(k,3.2,amp==='r'?'#ff4b4b':'#ff75a5');
  const pkt=(p,r,a,b)=>{const [x,y]=X(p);mg.fillStyle=b;mg.beginPath();mg.arc(x,y,r+1.6,0,7);mg.fill();mg.fillStyle=a;mg.beginPath();mg.arc(x,y,r,0,7);mg.fill();};
  pkt(ORT.gate,3.6,'#72ead5','#0c0d1b');pkt(ORT.w,3.6,'#ffd27b','#0c0d1b');pkt(ORT.h,3.6,'#ffd27b','#0c0d1b');
  if(da)kugeln.forEach((o,i)=>pkt(o.m.position,i?2.3:3.4,'#fff','#0c0d1b'));
  const v=[s,c],q=Math.min((w/2-11)/Math.abs(v[0]||1e-6),(h/2/.86-12)/Math.abs(v[1]||1e-6));
  mg.scale(1,1/.86);const vx=-v[0]*q,vy=v[1]*q*.86;mg.fillStyle='#0c0d1b';mg.beginPath();mg.arc(vx,vy,8,0,7);mg.fill();mg.fillStyle='#fff9cb';mg.font='700 10px sans-serif';mg.textAlign='center';mg.fillText('V',vx,vy+3.6);}

/* ---------- Ereignis-Ringe ---------- */
const ringe=[],RG=new THREE.RingGeometry(.94,1,64);
function ring(p,c=0xffb5c8,g=1){const m=new THREE.Mesh(RG,new THREE.MeshBasicMaterial({color:c,transparent:true,side:THREE.DoubleSide,depthWrite:false,blending:THREE.AdditiveBlending}));m.rotation.x=-Math.PI/2;m.position.copy(p);scene.add(m);ringe.push({m,t:0,g});}
const EVP={a:W(186,203,860),s:ORT.gate,w:ORT.w,h:ORT.h,l:ORT.led[0]};

/* ---------- Kamera: Ziehen dreht, Rad/Zwei Finger zoomt ---------- */
const HOT={a:ORT.kette,s:ORT.gate,w:ORT.w,h:ORT.h,l:ORT.led[1].clone().add(V(0,.3,0)),k:ORT.s1.clone().add(V(0,.75,0))},hs={};for(const k in HOT)hs[k]=$('hs_'+k);
const orb={az:-.62,el:.2,d:1},camP=V(0,0,0),camT=V(0,2,0),wP=V(0,0,0),wT=V(0,0,0),v3=V(0,0,0);
let mx=0,my=0,weg=0,pinch=0,zuletzt=-1e9;const ptrs=new Map(),pd=()=>{const [a,b]=[...ptrs.values()];return Math.hypot(a[0]-b[0],a[1]-b[1])||1;};
const ray=new THREE.Raycaster(),ndc=new THREE.Vector2();
function pick(e){const r=canvas.getBoundingClientRect();ndc.set((e.clientX-r.left)/r.width*2-1,-(e.clientY-r.top)/r.height*2+1);ray.setFromCamera(ndc,cam);const h=ray.intersectObjects(tipp)[0];return h?h.object.userData.cmd:null;}
canvas.addEventListener('pointerdown',e=>{zuletzt=performance.now();canvas.setPointerCapture(e.pointerId);ptrs.set(e.pointerId,[e.clientX,e.clientY]);weg=0;if(ptrs.size===2)pinch=pd();});
canvas.addEventListener('pointermove',e=>{const p=ptrs.get(e.pointerId);
  if(!p){mx=e.clientX/innerWidth-.5;my=e.clientY/innerHeight-.5;canvas.style.cursor=da&&pick(e)?'pointer':'';return;}
  const dx=e.clientX-p[0],dy=e.clientY-p[1];p[0]=e.clientX;p[1]=e.clientY;
  if(ptrs.size===2){const n=pd();orb.d=clamp(orb.d*pinch/n,.3,1.4);pinch=n;weg=99;return;}
  weg+=Math.abs(dx)+Math.abs(dy);orb.az-=dx*.006;orb.el=clamp(orb.el+dy*.005,-.02,1.3);if(weg>6)stage.classList.add('used');});
const hoch=e=>{if(ptrs.delete(e.pointerId)&&e.type==='pointerup'&&weg<6){if(!da){fertig();return;}const c=pick(e);if(c)P1.cmd(c);}};
canvas.addEventListener('pointerup',hoch);canvas.addEventListener('pointercancel',hoch);
canvas.addEventListener('wheel',e=>{e.preventDefault();zuletzt=performance.now();orb.d=clamp(orb.d*Math.exp(e.deltaY*.0012),.3,1.4);},{passive:false});
function size(){const w=canvas.clientWidth,h=canvas.clientHeight;if(!w||!h)return;R.setSize(w,h,false);composer.setSize(w,h);cam.aspect=w/h;cam.updateProjectionMatrix();sky.material.uniforms.uA.value=w/h;}
new ResizeObserver(size).observe(canvas);size();

/* ---------- Aufbau: Teile fliegen Schritt fuer Schritt nach Bauanleitung ein, Schienen zeichnen sich, dann geht die Sonne auf ---------- */
const DAUER=10.5,ENDE=12.4;let T0=0,da=false,letzterStoss=0,schritt=-1;
{let i=0;const n=teile.length;for(const t of teile){t.t0=.5+DAUER*.86*Math.pow(i++/n,.88);t.d=t.schiene?1.25:.85;const a=i*2.4;
  t.von=V(Math.cos(a)*(420+i%5*70),180+i%7*60,Math.sin(a)*(420+i%4*80));if(/abel/.test(t.name))t.von.multiplyScalar(.12);t.ach=V(Math.sin(i*1.7),Math.cos(i*2.3),Math.sin(i*.9)).normalize();t.dreh=/abel/.test(t.name)?0:(i%2?1:-1)*(1.8+i%3);}}
function aufbau(){da=false;T0=performance.now();schritt=-1;stage.classList.remove('ready','used');stage.classList.add('baut');fest.visible=extra.visible=false;kette.count=mitn.count=0;kugeln.forEach(o=>o.m.visible=false);
  teile.forEach(t=>{t.g.visible=false;t.fertig=false;if(t.u)t.u.value=0;});orb.az=-.62;orb.el=.2;orb.d=1;}
function fertig(){da=true;stage.classList.remove('baut');stage.classList.add('ready');teile.forEach(t=>t.g.visible=false);fest.visible=extra.visible=true;kette.count=GL;mitn.count=27;kugeln.forEach(o=>o.m.visible=true);
  ring(V(0,-.1,0),0xff75a5,7);if(P1.slam&&!RUHIG)P1.slam('Parcours 1','Aufbau komplett · '+teile.length+' Baugruppen','titel');}
P1.aufbau=aufbau;$('bau_x').onclick=fertig;$('bau_r').onclick=aufbau;
const mA=new THREE.Matrix4(),mB=new THREE.Matrix4();
function bauen(t){let hoehe=0;
  for(const p of teile){const u=(t-p.t0)/p.d;if(u<0)continue;if(p.fertig){hoehe=Math.max(hoehe,p.c.y);continue;}p.g.visible=true;
    if(p.s!==schritt&&p.s>schritt){schritt=p.s;const n=DAT.titel[p.s];$('bau_n').textContent=String(schritt).padStart(2,'0');if(n)$('bau_t').textContent=n.replace(/ue/g,'ü').replace(/ae/g,'ä');}
    const e=1-Math.pow(1-Math.min(1,u),4),r=1-e;
    if(p.schiene){p.g.matrix.identity();p.u.value=u>=1?2:glatt(Math.min(1,u))*1.16;}
    else{mA.makeRotationAxis(p.ach,p.dreh*r).setPosition(p.c.x+p.von.x*r,p.c.y+p.von.y*r,p.c.z+p.von.z*r);p.g.matrix.copy(mA.multiply(mB.makeTranslation(-p.c.x,-p.c.y,-p.c.z)));
      const l=u<.55?.25:Math.max(0,1-(u-.55)/.75)*1.3;p.g.children.forEach(m=>{m.material.emissive.copy(rosa);m.material.emissiveIntensity=l;});}
    hoehe=Math.max(hoehe,p.c.y*Math.min(1,u*1.5));
    if(u>=1.3){p.fertig=true;p.g.matrix.identity();p.g.children.forEach(m=>m.material.emissiveIntensity=0);if(t-letzterStoss>.42){letzterStoss=t;ring(V((p.c.x-186)*MM,(p.c.y-6)*MM,(p.c.z+129)*MM),0xff75a5,.55);}}}
  const k=clamp((t-DAUER*.45)/2.6,0,1);kette.count=Math.floor(GL*glatt(k));mitn.count=Math.floor(27*glatt(k));lauf+=k*(1-k)*.12;
  $('bau_p').style.width=(clamp(t/DAUER,0,1)*100).toFixed(1)+'%';if(t>ENDE)fertig();return hoehe;}

/* ---------- Hauptschleife ---------- */
const st={s:0,w:0,h:0,led:0,err:0,sonne:0,hoehe:0,w1:1,w2:0,h1:1,h2:0},col=new THREE.Color();let last=performance.now(),erst=true;
const ziel=(k,i)=>{const p=SEG[k].P,a=p[Math.min(p.length-1,i)],b=p[0];return Math.atan2(-(a.z-b.z),a.x-b.x);};
const WI={w1:ziel('w1',10),w2:ziel('w2',14),h1:ziel('h1',10),h2:ziel('h2',10)};
aufbau();if(RUHIG)fertig();
function loop(now){
  requestAnimationFrame(loop);if(document.hidden)return;
  const dt=Math.min(.05,(now-last)/1000);last=now;const S=P1.S,t=(now-T0)/1000;let hh=0;
  if(!da)hh=bauen(t);
  const e=1-Math.pow(.0006,dt),amp=P1.amp||'g',bu=da?1:clamp(t/ENDE,0,1);
  /* Kamera: im Aufbau tief und nah herum, waechst mit dem Turm, am Ende zurueck */
  if(da&&P1.view!=='f'&&!ptrs.size&&now-zuletzt>5000)orb.az+=dt*.06;
  const folgen=P1.view==='f'&&da,ia=1-glatt(bu),fit=clamp(.92/cam.aspect,1,1.9);
  st.hoehe+=((da?0:hh*MM)-st.hoehe)*(1-Math.pow(.15,dt));
  if(folgen)wT.copy(kugeln[0].m.position);else{wT.set(0,da?6.9:2.2+Math.min(4.7,st.hoehe*.5),0);wT.y-=clamp((1-cam.aspect)*1.6,0,1.2);}
  const r=(folgen?9:36*fit)*orb.d*(1-ia*.42),az=orb.az+ia*4.6,el=folgen?Math.max(orb.el,.34):orb.el+ia*.16;
  wP.set(Math.sin(az)*Math.cos(el),Math.sin(el),Math.cos(az)*Math.cos(el)).multiplyScalar(r).add(wT);
  const k=erst?1:1-Math.pow(folgen?.02:.0012,dt);camP.lerp(wP,k);camT.lerp(wT,k);cam.position.set(camP.x+mx*.9,camP.y-my*.6,camP.z);cam.lookAt(camT);
  if(da)rollen(dt);
  /* Stimmung: im Aufbau Nacht, zum Schluss Sonnenaufgang; bei Stoerung rot */
  st.sonne+=((da?1:glatt(clamp((t-DAUER*.62)/(ENDE-DAUER*.62),0,1)))-st.sonne)*(1-Math.pow(.05,dt));st.err+=((amp==='r'&&da?1:0)-st.err)*(1-Math.pow(.01,dt));
  const U=sky.material.uniforms;U.uSun.value=st.sonne;U.uErr.value=st.err;U.uX.value=-(az)*.22;U.uZ.value=now/1000;U.uH.value=cam.aspect<1?.3:.27;
  sun.intensity=(1.3+1.9*st.sonne)*(1-.55*st.err);rim.intensity=1.6+1.4*st.sonne;rim.color.setHex(0xff4fa8).lerp(col.setHex(0xff1e1e),st.err);R.toneMappingExposure=.85+.17*st.sonne;
  st.s+=((S&&S.stopp?1:0)-st.s)*(1-Math.pow(.00001,dt));stift.position.y=ORT.gate.y+st.s*.42;
  const w2=!!(S&&S.weiche===2),h2=!!(S&&S.hebel===2);st.w+=((w2?WI.w2:WI.w1)-st.w)*e;zW.rotation.y=st.w;st.h+=((h2?WI.h2:WI.h1)-st.h)*e;zH.rotation.y=st.h;
  const akt={w1:!w2,w2,h1:!h2,h2};for(const b in AST){st[b]+=((akt[b]?1:0)-st[b])*e*.6;AST[b].forEach(m=>{m.opacity=.2+.8*st[b];m.depthWrite=st[b]>.5;});}
  col.setHex(amp==='r'?0xff2a1f:amp==='o'?0xff9500:0x2bffc0);const an=amp==='r'?(now/150|0)%2===0:amp==='o'?(now/1000|0)%2===0:true;
  st.led+=((S&&S.leds&&an&&da?1:0)-st.led)*(1-Math.pow(.00001,dt));ledM.forEach(m=>m.emissive.copy(col).multiplyScalar(st.led*.95));ledL.forEach(L=>{L.color.copy(col);L.intensity=st.led*2.4;});
  glow.material.color.setHex(0xff4f9a).lerp(col.setHex(0xff2a1f),st.err);glow.material.opacity=(.12+.03*Math.sin(now/900))*(.4+.6*st.sonne);
  if(S&&S.aufzug&&da)lauf=(lauf+HUB*dt)%KL;ketteStellen();
  while(P1.events.length){const ev=P1.events.shift();if(da&&EVP[ev])ring(EVP[ev]);}
  for(let i=ringe.length-1;i>=0;i--){const o=ringe[i];o.t+=dt;const s=(.3+o.t*2.4)*o.g;o.m.scale.setScalar(s);o.m.material.opacity=Math.max(0,1-o.t/1.1);if(o.t>1.1){scene.remove(o.m);o.m.material.dispose();ringe.splice(i,1);}}
  R.shadowMap.autoUpdate=!da||!!(S&&S.aufzug)||(now/500|0)%4===0;
  composer.render();karte(now,['L','L2','R',w2?'w2':'w1','m',h2?'h2':'h1','ret'],amp);
  const cw=canvas.clientWidth,ch=canvas.clientHeight;
  for(const h in HOT){v3.copy(HOT[h]).project(cam);hs[h].style.transform=v3.z>1?'translate(-999px,0)':'translate('+((v3.x+1)/2*cw).toFixed(1)+'px,'+((1-v3.y)/2*ch).toFixed(1)+'px)';}
  if(erst){erst=false;frame.remove();}
}
requestAnimationFrame(loop);
</script>
</body>
</html>
)DASH";
