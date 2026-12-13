// 网页遥控器客户端界面

#if WEB_RC_ENABLED

const char webRCIndexHtml[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0,maximum-scale=1.0,user-scalable=no">
<title>欣薇无人机遥控器</title>
<style>
/*======== 响应式变量 ========*/
:root{
  --js-size:clamp(150px,min(50vw,62vh),420px);
  --knob-size:calc(var(--js-size)*0.25);
  --pad:clamp(6px,1.5vmin,15px);
  --gap:clamp(6px,1.5vmin,15px);
}
/*======== 通用样式 ========*/
*{margin:0;padding:0;box-sizing:border-box;-webkit-tap-highlight-color:transparent;touch-action:none;user-select:none}
body{font-family:'Roboto Mono',Arial,"Microsoft YaHei",sans-serif;background:#3c3c3c;color:#fff;overflow:hidden;height:100vh;height:100dvh;width:100vw}
.container{width:100%;height:100%;display:flex;flex-direction:column;padding:var(--pad);gap:var(--gap);max-width:1200px;margin:0 auto;overflow:hidden}

/*======== 顶部状态栏 ========*/
.header {
  text-align: center;
  padding: 6px 10px;
  background: rgba(30,30,30,.9);
  border-radius: 12px;
  border: 2px solid rgba(150,150,150,.3);
  box-shadow: 0 4px 16px rgba(0,0,0,.4);
  backdrop-filter: blur(10px)
}

.header h1 {
  font-size: 1.1rem;
  color: #ffffff;
  margin-bottom: 4px;
}

.status-bar {
  display: flex;
  justify-content: center;
  align-items: center;
  gap: clamp(4px,1.2vmin,10px);
  flex-wrap: nowrap;
  overflow: hidden;
  margin-top: 4px;
}

.status-item {
  display: flex;
  align-items: center;
  gap: 4px;
  padding: 2px 5px;
  background: rgba(0,0,0,.3);
  border-radius: 6px;
  border: 1px solid rgba(255,255,255,.1);
  font-size: clamp(0.58rem,1.8vmin,0.7rem);
  white-space: nowrap;
  flex-shrink: 1;
  min-width: 0;
}

.status-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  display: inline-block;
}

.status-dot.connected { background: #0f8; box-shadow: 0 0 8px #0f8; }
.status-dot.disconnected { background: #f33; box-shadow: 0 0 8px #f33; }
.status-dot.warning { background: #ff9; box-shadow: 0 0 8px #ff9; }

/*======== 内容区 ========*/
.content{display:flex;flex:1;gap:var(--gap);overflow:hidden;min-height:0}
.joystick-container{flex:1;display:flex;flex-direction:column;justify-content:center;align-items:center;background:rgba(0,0,0,.4);border-radius:20px;padding:clamp(8px,1.5vmin,15px);border:2px solid rgba(255,255,255,0.15);box-shadow:inset 0 0 30px rgba(0,0,0,.5)}
.joystick-title{font-size:clamp(0.75rem,2.2vmin,1.1rem);color:#cccccc}
.joystick-wrapper{width:100%;height:var(--js-size);display:flex;justify-content:center;align-items:center;position:relative;margin-top:clamp(4px,2vh,20px);}
.joystick{width:var(--js-size);height:var(--js-size);background:radial-gradient(circle at 30% 30%,rgba(255,255,255,.1),rgba(0,0,0,.3));border-radius:50%;position:relative;border:2px solid rgba(255,255,255,0.2);box-shadow:inset 0 0 20px rgba(0,0,0,.5),0 8px 25px rgba(0,0,0,.5);overflow:hidden}
.joystick::before{content:'';position:absolute;top:50%;left:50%;width:2px;height:100%;background:linear-gradient(to bottom,transparent,rgba(255,255,255,.15),transparent);transform:translate(-50%,-50%)}
.joystick::after{content:'';position:absolute;top:50%;left:50%;width:100%;height:2px;background:linear-gradient(to right,transparent,rgba(255,255,255,.15),transparent);transform:translate(-50%,-50%)}
.joystick-knob{width:var(--knob-size);height:var(--knob-size);background:radial-gradient(circle at 30% 30%,#fff,#cccccc);border-radius:50%;position:absolute;top:50%;left:50%;transform:translate(-50%,-50%);border:2px solid rgba(255,255,255,.7);box-shadow:0 4px 15px rgba(0,0,0,.5),inset 0 0 10px rgba(255,255,255,.5);cursor:move;transition:transform .1s ease-out;z-index:10}

/*======== 按钮区 ========*/
.buttons-container{flex:.55;display:flex;flex-direction:column;gap:10px;padding:12px;background:rgba(0,0,0,.4);border-radius:20px;border:2px solid rgba(150,150,150,.3);box-shadow:inset 0 0 20px rgba(0,0,0,.5)}
.buttons-grid{display:grid;grid-template-columns:repeat(6,1fr);grid-template-rows:repeat(2,1fr);gap:8px;flex:1}
.buttons-grid>button{grid-column:span 2}
.buttons-grid>button:nth-child(4),.buttons-grid>button:nth-child(5){grid-column:span 3}
.button{background:linear-gradient(145deg,#484848,#383838);border:none;border-radius:10px;color:#fff;font-size:.85rem;font-weight:bold;display:flex;flex-direction:column;justify-content:center;align-items:center;text-align:center;padding:10px 5px;cursor:pointer;transition:all .15s cubic-bezier(.4,0,.2,1);box-shadow:0 3px 10px rgba(0,0,0,.3),inset 0 1px 0 rgba(255,255,255,.1);position:relative}
.button:hover{background:linear-gradient(145deg,#565656,#464646);transform:translateY(-1px)}
.button.active{background:linear-gradient(145deg,#1a73e8,#0d47a1);box-shadow:0 0 15px rgba(26,115,232,.6),inset 0 1px 0 rgba(255,255,255,.2);transform:scale(.95)}
.button:active{transform:scale(.92)}
.button-icon{font-size:1.1rem;margin-bottom:4px}

/*======== 调试控制台 ========*/
.console-panel{background:rgba(10,10,10,.95);border-radius:12px;border:1px solid rgba(100,100,100,.4);padding:10px;flex-shrink:0;max-height:min(200px,35vh);display:flex;flex-direction:column;gap:6px}
.console-output{flex:1;overflow-y:auto;font-family:'Courier New',monospace;font-size:0.7rem;color:#00ff88;min-height:80px;max-height:130px;word-break:break-all;-webkit-overflow-scrolling:touch}
.console-output div{padding:1px 0;border-bottom:1px solid rgba(255,255,255,.03)}

/*======== 动画 ========*/
@keyframes pulse{0%{box-shadow:0 0 0 0 rgba(67,97,238,.7)}70%{box-shadow:0 0 0 12px rgba(67,97,238,0)}100%{box-shadow:0 0 0 0 rgba(67,97,238,0)}}
.joystick.active{animation:pulse 1.5s infinite}
@keyframes fadeIn{from{opacity:0;transform:translateY(20px)}to{opacity:1;transform:translateY(0)}}
.container>*{animation:fadeIn .5s ease-out}

/*======== 竖屏自适应 ========*/
@media (orientation:portrait){
  :root{--js-size:clamp(120px,40vw,240px);--knob-size:calc(var(--js-size)*0.25)}
  .content{
    display:grid;
    grid-template-columns:repeat(2,minmax(0,1fr));
    grid-template-rows:auto auto;
    height:auto;
    flex:none;
    overflow:visible;
  }
  .buttons-container{grid-column:1/3;grid-row:1}
  .content>.joystick-container:first-child{grid-column:1;grid-row:2;min-width:0;overflow:hidden}
  .content>.joystick-container:last-child{grid-column:2;grid-row:2;min-width:0;overflow:hidden}
  .header h1{font-size:clamp(0.85rem,3.5vw,1.1rem)}
  .status-bar{gap:5px;flex-wrap:wrap;justify-content:center}
  .status-item{font-size:clamp(0.6rem,2.5vw,0.7rem);padding:2px 5px}
  .attitude-panel{height:clamp(96px,15vh,140px);gap:14px;padding:6px 12px}
  .motor-panel{height:clamp(104px,16vh,150px);gap:14px;padding:6px 12px}
}

/*======== 小屏横屏自适应（高度≤420px）========*/
@media (max-height:420px) and (orientation:landscape){
  :root{--js-size:clamp(120px,min(42vw,44vh),240px);--knob-size:calc(var(--js-size)*0.25)}
  .joystick-title{font-size:0.72rem}
  .header h1{font-size:0.82rem}
  .header{padding:3px 8px}
  .header h1{margin-bottom:2px}
  .status-bar{margin-top:2px;gap:4px}
  .status-item{font-size:0.58rem;padding:2px 4px}
  .button{font-size:0.68rem;padding:5px 3px}
  .button-icon{font-size:0.88rem;margin-bottom:2px}
}
/*======== 头部电压指示 ========*/
.volt-item{flex-shrink:0;gap:5px}
.volt-item #battery{font-weight:bold;font-variant-numeric:tabular-nums}
.volt-warn{font-weight:bold;font-size:.9em}
.volt-ok #battery{color:#00ff88}
.volt-low #battery,.volt-low .volt-warn{color:#ffdd55}
.volt-crit #battery,.volt-crit .volt-warn{color:#ff6666}
.volt-crit{background:rgba(255,51,51,.18)!important;border-color:rgba(255,80,80,.5)!important;animation:voltBlink 1s infinite}
.volt-absent #battery{color:#888}
@keyframes voltBlink{0%,100%{box-shadow:0 0 0 0 rgba(255,60,60,0)}50%{box-shadow:0 0 10px 2px rgba(255,60,60,.55)}}
/*======== 姿态仪（重力传感器实时姿态） ========*/
.attitude-panel{flex-shrink:0;display:flex;align-items:center;justify-content:center;gap:clamp(12px,3vw,34px);height:clamp(112px,20vh,180px);background:rgba(0,0,0,.4);border-radius:20px;border:2px solid rgba(255,255,255,.15);box-shadow:inset 0 0 30px rgba(0,0,0,.5);padding:8px clamp(12px,3vw,28px)}
.att-instrument{height:100%;aspect-ratio:1/1;flex-shrink:0;filter:drop-shadow(0 4px 12px rgba(0,0,0,.5))}
.att-instrument svg{width:100%;height:100%;display:block}
.att-side{display:flex;flex-direction:column;gap:6px;min-width:0}
.att-title{font-size:clamp(.62rem,1.8vmin,.78rem);color:#bbb;letter-spacing:1px;text-align:center;margin-bottom:2px}
.att-readouts{display:flex;flex-direction:column;gap:6px}
.att-read{display:flex;align-items:center;justify-content:space-between;gap:16px;background:rgba(0,0,0,.35);border:1px solid rgba(255,255,255,.1);border-radius:8px;padding:4px 12px;min-width:clamp(110px,26vw,150px)}
.att-label{color:#9a9a9a;font-size:clamp(.62rem,1.8vmin,.78rem)}
.att-val{color:#00ff88;font-weight:bold;font-size:clamp(.78rem,2.2vmin,.95rem);font-variant-numeric:tabular-nums;min-width:3.2em;text-align:right}
.attitude-panel.stale .att-val{color:#777}
.att-moving{transition:transform .1s linear}
.att-level-btn{margin-top:2px;background:linear-gradient(145deg,#1a73e8,#0d47a1);border:none;border-radius:8px;color:#fff;font-size:clamp(.68rem,2vmin,.82rem);font-weight:bold;padding:6px 10px;cursor:pointer;transition:all .15s;box-shadow:0 3px 10px rgba(0,0,0,.3),inset 0 1px 0 rgba(255,255,255,.15);touch-action:manipulation}
.att-level-btn:hover{filter:brightness(1.12)}
.att-level-btn:active{transform:scale(.96)}
.att-level-btn:disabled{opacity:.5;cursor:default}
/*======== 四电机布局区块 ========*/
.motor-panel{flex-shrink:0;display:flex;align-items:center;justify-content:center;gap:clamp(12px,3vw,34px);height:clamp(120px,21vh,190px);background:rgba(0,0,0,.4);border-radius:20px;border:2px solid rgba(255,255,255,.15);box-shadow:inset 0 0 30px rgba(0,0,0,.5);padding:8px clamp(12px,3vw,28px)}
.motor-fig{height:100%;aspect-ratio:1/1;flex-shrink:0;filter:drop-shadow(0 4px 12px rgba(0,0,0,.5))}
.motor-fig svg{width:100%;height:100%;display:block}
.motor-side{display:flex;flex-direction:column;gap:6px;min-width:0}
.motor-title{font-size:clamp(.62rem,1.8vmin,.78rem);color:#bbb;letter-spacing:1px;text-align:center}
.motor-reads{display:flex;gap:8px}
.motor-read{flex:1;display:flex;flex-direction:column;align-items:center;background:rgba(0,0,0,.35);border:1px solid rgba(255,255,255,.1);border-radius:8px;padding:4px 10px;min-width:clamp(80px,20vw,110px)}
.motor-read .lbl{color:#9a9a9a;font-size:clamp(.56rem,1.6vmin,.68rem)}
.motor-read .val{font-weight:bold;font-size:clamp(.8rem,2.4vmin,1rem);font-variant-numeric:tabular-nums;color:#00ff88}
.motor-legend{display:flex;flex-direction:column;gap:2px;font-size:clamp(.56rem,1.7vmin,.72rem);color:#bbb}
.motor-legend .row{display:flex;justify-content:space-between;gap:10px}
.dir-cw{color:#ffdd55}
.dir-ccw{color:#66ccff}
/*======== 横屏隐藏新增区块（姿态仪/电机），仅竖屏展示；置于基础样式之后以覆盖 display:flex ========*/
@media (orientation:landscape){
  .attitude-panel,.motor-panel{display:none}
}
/*======== 版权页脚 ========*/
.footer{text-align:center;font-size:0.6rem;color:rgba(255,255,255,.35);padding:2px 0;flex-shrink:0;line-height:1;letter-spacing:.5px;}
.footer a{color:rgba(255,255,255,.3);text-decoration:none}
.footer a:hover{color:rgba(255,255,255,.55)}
</style>
</head>
<body>
<div class="container">
  <!-- 顶部状态栏 -->
  <div class="header">
    <div class="status-bar">
      <div class="status-item"><span class="status-dot" id="status-dot"></span><span id="connection-text">连接中...</span></div>
      <div class="status-item" id="armed-status-item" style="background:rgba(255,51,51,0.15)"><span id="armed-status" style="color:#ff6666">已上锁</span></div>
      <div class="status-item volt-item" id="volt-item" title="电池电压"><span id="volt-ico">🔋</span><span id="battery">-</span><span class="volt-warn" id="volt-warn"></span></div>
      <div class="status-item"><span>飞行模式</span><span id="flight-mode">自稳</span></div>
      <div class="status-item"><span>遥控延迟</span><span id="latency">-</span></div>
      <div class="status-item"><span>丢包率</span><span id="packet-loss">0%</span></div>
      <div class="status-item"><span>油门:</span><span id="left-y">0</span><span>%</span></div>
      <div class="status-item"><span>偏航:</span><span id="left-x">0</span></div>
      <div class="status-item"><span>横滚:</span><span id="right-x">0</span></div>
      <div class="status-item"><span>俯仰:</span><span id="right-y">0</span></div>
    </div>
  </div>

  <div class="content">
    <!-- 左摇杆 -->
    <div class="joystick-container">
      <div class="joystick-title">左摇杆 (油门/偏航)</div>
      <div class="joystick-wrapper">
        <div class="joystick" id="joystick-left"><div class="joystick-knob" id="knob-left"></div></div>
      </div>
    </div>

    <!-- 按钮区 -->
    <div class="buttons-container">
      <div class="buttons-grid" id="buttons-container"></div>
    </div>

    <!-- 右摇杆 -->
    <div class="joystick-container">
      <div class="joystick-title">右摇杆 (俯仰/横滚)</div>
      <div class="joystick-wrapper">
        <div class="joystick" id="joystick-right"><div class="joystick-knob" id="knob-right"></div></div>
      </div>
    </div>
  </div>

  <!-- 姿态仪：重力传感器实时姿态（机头/机尾形态 + 天地线 + 航向罗盘） -->
  <div id="attitude-panel" class="attitude-panel">
    <div class="att-instrument">
      <svg viewBox="0 0 200 200" aria-label="姿态仪">
        <defs>
          <clipPath id="attClip"><circle cx="100" cy="100" r="86"/></clipPath>
          <radialGradient id="attGlass" cx="35%" cy="30%" r="75%">
            <stop offset="0%" stop-color="rgba(255,255,255,.18)"/>
            <stop offset="55%" stop-color="rgba(255,255,255,0)"/>
          </radialGradient>
        </defs>
        <!-- 表盘底色 -->
        <circle cx="100" cy="100" r="94" fill="#111"/>
        <g clip-path="url(#attClip)">
          <!-- 天地线 + 俯仰梯度（随横滚旋转、随俯仰平移） -->
          <g id="att-horizon">
            <rect x="-200" y="-400" width="600" height="500" fill="#2f7fc4"/>
            <rect x="-200" y="100" width="600" height="500" fill="#8a5a2b"/>
            <line x1="-200" y1="100" x2="400" y2="100" stroke="#fff" stroke-width="2.5"/>
            <g stroke="#fff" stroke-width="1.6" font-size="7" fill="#fff" font-family="Arial" text-anchor="middle">
              <line x1="80" y1="84" x2="120" y2="84"/><text x="128" y="87">10</text>
              <line x1="70" y1="68" x2="130" y2="68"/><text x="138" y="71">20</text>
              <line x1="80" y1="116" x2="120" y2="116"/><text x="128" y="119">10</text>
              <line x1="70" y1="132" x2="130" y2="132"/><text x="138" y="135">20</text>
            </g>
          </g>
          <!-- 航向罗盘（随偏航旋转） -->
          <g id="att-compass" font-family="Arial" font-weight="bold" text-anchor="middle">
            <g stroke="rgba(255,255,255,.85)" stroke-width="2">
              <line x1="100" y1="16" x2="100" y2="26"/>
              <line x1="184" y1="100" x2="174" y2="100"/>
              <line x1="100" y1="184" x2="100" y2="174"/>
              <line x1="16" y1="100" x2="26" y2="100"/>
            </g>
            <text x="100" y="40" font-size="15" fill="#ff5555">N</text>
            <text x="163" y="105" font-size="13" fill="#fff">E</text>
            <text x="100" y="170" font-size="13" fill="#fff">S</text>
            <text x="37" y="105" font-size="13" fill="#fff">W</text>
          </g>
        </g>
        <!-- 固定飞机参考符号（俯视剪影：机头朝上，后掠主翼 + 尾翼） -->
        <path d="M100 50 L104 84 L144 102 L144 109 L104 102 L104 126 L119 137 L119 143 L100 137 L81 143 L81 137 L96 126 L96 102 L56 109 L56 102 L96 84 Z"
              fill="#ffcc00" stroke="rgba(0,0,0,.55)" stroke-width="1.5" stroke-linejoin="round"/>
        <!-- 顶部固定航向指针 -->
        <path d="M92 9 L108 9 L100 21 Z" fill="#fff"/>
        <!-- 玻璃高光 + 外圈 -->
        <circle cx="100" cy="100" r="86" fill="url(#attGlass)"/>
        <circle cx="100" cy="100" r="86" fill="none" stroke="rgba(0,0,0,.5)" stroke-width="2"/>
        <circle cx="100" cy="100" r="93" fill="none" stroke="#9a9a9a" stroke-width="3"/>
      </svg>
    </div>
    <div class="att-side">
      <div class="att-title">姿态 · 重力传感器</div>
      <div class="att-readouts">
        <div class="att-read"><span class="att-label">横滚 Roll</span><span class="att-val" id="att-roll">--</span></div>
        <div class="att-read"><span class="att-label">俯仰 Pitch</span><span class="att-val" id="att-pitch">--</span></div>
        <div class="att-read"><span class="att-label">航向 Hdg</span><span class="att-val" id="att-yaw">--</span></div>
      </div>
      <button id="att-level-btn" class="att-level-btn" title="把当前姿态记为水平参考（仅影响显示，不影响飞控）">一键校准</button>
    </div>
  </div>

  <!-- 四电机布局：从机头开始编号，标注预期转向 + 实时指令输出% + 输入电压/油门 -->
  <div id="motor-panel" class="motor-panel">
    <div class="motor-fig">
      <svg viewBox="0 0 200 200" aria-label="四电机布局">
        <!-- 机臂 -->
        <g stroke="#666" stroke-width="7" stroke-linecap="round">
          <line x1="100" y1="100" x2="152" y2="48"/>
          <line x1="100" y1="100" x2="48"  y2="48"/>
          <line x1="100" y1="100" x2="152" y2="152"/>
          <line x1="100" y1="100" x2="48"  y2="152"/>
        </g>
        <!-- 机身 + 机头 -->
        <circle cx="100" cy="100" r="15" fill="#222" stroke="#888" stroke-width="2"/>
        <path d="M100 78 L107 92 L93 92 Z" fill="#ffcc00"/>
        <!-- #1 前右 FR(idx2) 逆时针 -->
        <g transform="translate(152,48)">
          <circle id="mot-circ-2" r="20" fill="#1a1a1a" stroke="#66ccff" stroke-width="2"/>
          <text y="-5" font-size="13" fill="#66ccff" text-anchor="middle">↺</text>
          <text id="mot-pct-2" y="11" font-size="11" font-weight="bold" fill="#fff" text-anchor="middle">0%</text>
          <text y="-26" font-size="9" fill="#ccc" text-anchor="middle">#1 前右</text>
        </g>
        <!-- #4 前左 FL(idx3) 顺时针 -->
        <g transform="translate(48,48)">
          <circle id="mot-circ-3" r="20" fill="#1a1a1a" stroke="#ffdd55" stroke-width="2"/>
          <text y="-5" font-size="13" fill="#ffdd55" text-anchor="middle">↻</text>
          <text id="mot-pct-3" y="11" font-size="11" font-weight="bold" fill="#fff" text-anchor="middle">0%</text>
          <text y="-26" font-size="9" fill="#ccc" text-anchor="middle">#4 前左</text>
        </g>
        <!-- #2 后右 RR(idx1) 顺时针 -->
        <g transform="translate(152,152)">
          <circle id="mot-circ-1" r="20" fill="#1a1a1a" stroke="#ffdd55" stroke-width="2"/>
          <text y="-5" font-size="13" fill="#ffdd55" text-anchor="middle">↻</text>
          <text id="mot-pct-1" y="11" font-size="11" font-weight="bold" fill="#fff" text-anchor="middle">0%</text>
          <text y="32" font-size="9" fill="#ccc" text-anchor="middle">#2 后右</text>
        </g>
        <!-- #3 后左 RL(idx0) 逆时针 -->
        <g transform="translate(48,152)">
          <circle id="mot-circ-0" r="20" fill="#1a1a1a" stroke="#66ccff" stroke-width="2"/>
          <text y="-5" font-size="13" fill="#66ccff" text-anchor="middle">↺</text>
          <text id="mot-pct-0" y="11" font-size="11" font-weight="bold" fill="#fff" text-anchor="middle">0%</text>
          <text y="32" font-size="9" fill="#ccc" text-anchor="middle">#3 后左</text>
        </g>
      </svg>
    </div>
    <div class="motor-side">
      <div class="motor-title">电机输出 · 四轴布局</div>
      <div class="motor-reads">
        <div class="motor-read"><span class="lbl">输入电压</span><span class="val" id="mot-volt">-</span></div>
        <div class="motor-read"><span class="lbl">油门</span><span class="val" id="mot-thr">0%</span></div>
      </div>
      <div class="motor-legend">
        <div class="row"><span>#1 前右 FR·M2</span><span class="dir-ccw">↺ 逆时针</span></div>
        <div class="row"><span>#2 后右 RR·M1</span><span class="dir-cw">↻ 顺时针</span></div>
        <div class="row"><span>#3 后左 RL·M0</span><span class="dir-ccw">↺ 逆时针</span></div>
        <div class="row"><span>#4 前左 FL·M3</span><span class="dir-cw">↻ 顺时针</span></div>
      </div>
    </div>
  </div>

  <!-- 调试控制台面板（默认隐藏，点击调试按钮打开） -->
  <div id="console-panel" class="console-panel" style="display:none">
    <div id="console-output" class="console-output"></div>
    <div style="display:flex;gap:6px;touch-action:auto">
      <input id="console-input" placeholder="输入命令 (ps/imu/rc/arm/disarm/help)..."
        style="flex:1;background:rgba(0,0,0,.6);border:1px solid rgba(100,100,100,.5);border-radius:6px;color:#0f8;padding:4px 8px;font-size:0.7rem;font-family:'Courier New',monospace;touch-action:auto">
      <button onclick="sendConsoleCmd()" style="background:#1a73e8;border:none;border-radius:6px;color:#fff;padding:4px 10px;font-size:0.7rem;cursor:pointer;touch-action:auto">发送</button>
    </div>
  </div>

  <div class="footer">Powered by Edwardpro</div>

</div>

<script>
/*======================== 全局变量 ========================*/
let lastAnimationTime = 0;
let connectionOk = false;
let packetStats = { sent: 0, lost: 0 };
let latencyHistory = new Array(10).fill(0);
let latencyIndex = 0;
const SEND_INTERVAL = 50;  // ~20Hz 摇杆检测频率
const FORCE_SEND_INTERVAL = 200; // 静止时强制重发间隔（ms），保持飞控数据新鲜

const touches = new Map();
let leftStick  = {x:0, y:0, rawX:0, rawY:-100};
let rightStick = {x:0, y:0, rawX:0, rawY:0};

let lastSentValues = { throttle:0, roll:0, pitch:0, yaw:0 };
let lastForceSentTime = 0; // 上次强制重发的时间戳（performance.now()）
let currentValues  = { throttle:0, roll:0, pitch:0, yaw:0 };
const MIN_CHANGE_THRESHOLD = 0.5;

// 固定参数常量（替代前端参数调节面板，与后端 CONFIG_ 对应）
const DEADZONE = 3;   // 死区（已移至后端 stickDeadzone 统一处理，前端不再使用）
const EXPO    = 40;   // 指数曲线 40%
let consecutiveFails = 0; // 连续失败计数，>=3 才判定断连
let currentFlightMode = 2; // 当前飞行模式编号（与后端同步：2=自稳）

let buttonStates     = new Array(16).fill(false);
let lastButtonStates = new Array(16).fill(false);

let lastPressedButton = -1; // 最近一次操作的按鈕编号，用于后端返回时判断结果 toast
let consolePollingTimer = null;
let consoleLastTotal    = 0;   // 增量拉取游标：已展示到第 N 行
let consoleFetchInFlight = false; // 防并发：上次 fetch 未返回时跳过本次
let consolePanelOpen = false;
const CONSOLE_BASE_POLL_MS = 500;
const CONSOLE_CATCHUP_POLL_MS = 80;
const CONSOLE_PAGE_LIMIT = 20;

/*======================== 按钮配置（六宫格；kind 决定行为，bit 为协议位）========================*/
let armed = false; // 与后端同步的解锁状态
const buttonConfigs = [
  {kind:"arm",     icon:"🔓",label:"解锁", color:"#00ff88",desc:"解锁电机"},
  {kind:"estop",   bit:2, icon:"🛑",label:"急停", color:"#ff0055",desc:"紧急停止"},
  {kind:"mode",    icon:"🔄",label:"模式", color:"#00cfff",desc:"自稳→特技→定高 循环切换"},
  {kind:"console", icon:"🖥",label:"调试", color:"#4a9eff",desc:"调试控制台"},
  {kind:"refresh", icon:"⟳",label:"刷新", color:"#ffaa00",desc:"重新加载控制页面（自刷新）"}
];

/*======================== 初始化 ========================*/
function init() {
  initButtons();
  initNetwork();
  initPointerEvents();
  initAttitude();
  initMotors();
  requestAnimationFrame(animationLoop);
  requestAnimationFrame(initKnobPositions);
}

function initKnobPositions() {
  // 根据初始 rawY 将旋鈕定位到正确位置（左摇杆油门在底部）
  const joystick = document.getElementById('joystick-left');
  const knob     = document.getElementById('knob-left');
  const rect     = joystick.getBoundingClientRect();
  if (rect.width === 0) { requestAnimationFrame(initKnobPositions); return; } // 布局未就绪则重试
  const radius = rect.width / 2 - 10;
  const dy = -leftStick.rawY / 100 * radius; // rawY=-100 → dy=radius（底部）
  knob.style.transform = `translate(calc(-50% + 0px), calc(-50% + ${dy}px))`;
}

function initButtons() {
  const container = document.getElementById('buttons-container');
  container.innerHTML = '';
  buttonConfigs.forEach((cfg, idx) => {
    const btn = document.createElement('button');
    btn.className = 'button';
    btn.id = `btn-${idx}`;
    btn.title = cfg.desc;
    btn.innerHTML = `<div class="button-icon">${cfg.icon}</div><div>${cfg.label}</div>`;
    btn.style.border = `2px solid ${cfg.color}55`;
    btn.addEventListener('pointerdown', e => {
      e.preventDefault();
      handleButton(idx);
      if (navigator.vibrate) navigator.vibrate(20);
    });
    container.appendChild(btn);
  });
  updateArmButton();
}

function initNetwork() {
  updateConnectionStatus(true);
  setInterval(updateNetworkStatus, 2000);
}

function initPointerEvents() {
  [{ id:'joystick-left', side:'left' }, { id:'joystick-right', side:'right' }].forEach(js => {
    const el = document.getElementById(js.id);
    el.addEventListener('pointerdown', e => { e.preventDefault(); handlePointerStart(e, js.side); el.setPointerCapture(e.pointerId); });
    el.addEventListener('pointermove', e => { e.preventDefault(); handlePointerMove(e, js.side); });
    el.addEventListener('pointerup',   e => { e.preventDefault(); handlePointerEnd(e, js.side); });
    el.addEventListener('pointercancel', e => { e.preventDefault(); handlePointerEnd(e, js.side); });
    el.addEventListener('touchstart', e => e.preventDefault());
    el.addEventListener('touchmove',  e => e.preventDefault());
  });
}

/*======================== 动画循环 ========================*/
function animationLoop(timestamp) {
  if (timestamp - lastAnimationTime >= SEND_INTERVAL) {
    processJoystickInput();
    checkAndSendChanges();
    updateDisplayAll();
    lastAnimationTime = timestamp;
  }
  requestAnimationFrame(animationLoop);
}

/*======================== 姿态仪（重力传感器实时姿态） ========================*/
const ATT_PPD = 1.6;            // 俯仰梯度像素/度
let attTarget = { roll:0, pitch:0, yaw:0 };
let attShown  = { roll:0, pitch:0, yaw:0 };
let attValid  = false;
let attEls    = null;

function initAttitude() {
  attEls = {
    panel:   document.getElementById('attitude-panel'),
    horizon: document.getElementById('att-horizon'),
    compass: document.getElementById('att-compass'),
    roll:    document.getElementById('att-roll'),
    pitch:   document.getElementById('att-pitch'),
    yaw:     document.getElementById('att-yaw')
  };
  setInterval(pollAttitude, 120);   // ≈8Hz 轮询
  pollAttitude();
  requestAnimationFrame(attitudeRender);
  const lvlBtn = document.getElementById('att-level-btn');
  if (lvlBtn) lvlBtn.addEventListener('click', calibrateLevel);
}

function calibrateLevel() {
  const btn = document.getElementById('att-level-btn');
  btn.disabled = true;
  fetch('/web_rc/attitude/level', { method:'POST' }).then(r => r.json()).then(d => {
    showToast(d && d.ok ? '✅ 已把当前姿态设为水平参考' : '校准失败');
  }).catch(() => showToast('校准失败：连接异常'))
    .finally(() => { setTimeout(() => { btn.disabled = false; }, 600); });
}

/*======================== 四电机布局（实时指令输出 + 电压/油门） ========================*/
function initMotors() {
  setInterval(pollMotors, 150);   // ≈6.7Hz 轮询
  pollMotors();
}

function pollMotors() {
  if (document.getElementById('motor-panel').offsetParent === null) return; // 横屏隐藏时不轮询
  fetch('/web_rc/motors').then(r => r.json()).then(d => {
    const m = d.m || [0,0,0,0];
    for (let i = 0; i < 4; i++) {
      const pct = Math.round(m[i] || 0);
      const txt = document.getElementById('mot-pct-' + i);
      if (txt) txt.textContent = pct + '%';
      const circ = document.getElementById('mot-circ-' + i);
      if (circ) circ.setAttribute('stroke-opacity', (0.35 + 0.65 * Math.min(1, pct / 100)).toFixed(2));
    }
    const v = parseFloat(d.voltage);
    const ve = document.getElementById('mot-volt');
    if (v > 0.5) {
      ve.textContent = v.toFixed(2) + 'V';
      ve.style.color = v < 3.3 ? '#ff6666' : v < 3.5 ? '#ffdd55' : '#00ff88';
    } else { ve.textContent = '-'; ve.style.color = '#888'; }
    document.getElementById('mot-thr').textContent = Math.round(d.throttle || 0) + '%';
  }).catch(() => {});
}

function pollAttitude() {
  if (document.getElementById('attitude-panel').offsetParent === null) return; // 横屏隐藏时不轮询
  fetch('/web_rc/attitude').then(r => r.json()).then(d => {
    attTarget.roll  = +d.roll  || 0;
    attTarget.pitch = +d.pitch || 0;
    attTarget.yaw   = +d.yaw   || 0;
    attValid = true;
  }).catch(() => { attValid = false; });
}

function attitudeRender() {
  if (attEls) {
    const k = 0.22;   // 平滑系数
    attShown.roll  += (attTarget.roll  - attShown.roll)  * k;
    attShown.pitch += (attTarget.pitch - attShown.pitch) * k;
    // 偏航取最短路径插值，避免 ±180° 跳变
    const dy = ((attTarget.yaw - attShown.yaw + 540) % 360) - 180;
    attShown.yaw += dy * k;

    const roll = attShown.roll, pitch = attShown.pitch;
    const heading = ((-attShown.yaw) % 360 + 360) % 360;  // FLU 右转为负 → 航向取反
    attEls.horizon.setAttribute('transform', `rotate(${-roll} 100 100) translate(0 ${pitch * ATT_PPD})`);
    attEls.compass.setAttribute('transform', `rotate(${-heading} 100 100)`);

    if (attValid) {
      attEls.panel.classList.remove('stale');
      attEls.roll.textContent  = roll.toFixed(0) + '°';
      attEls.pitch.textContent = pitch.toFixed(0) + '°';
      attEls.yaw.textContent   = heading.toFixed(0) + '°';
    } else {
      attEls.panel.classList.add('stale');
      attEls.roll.textContent = attEls.pitch.textContent = attEls.yaw.textContent = '--';
    }
  }
  requestAnimationFrame(attitudeRender);
}

/*======================== 摇杆曲线处理 ========================*/
// 仅做 expo 曲线，死区由后端 stickDeadzone 统一处理（对齐 SBUS 模式）
function applyCurve(value) {
  const absVal = Math.abs(value);
  const expoFactor = EXPO / 100;
  let curved = absVal * (1 - expoFactor) + Math.pow(absVal, 3) * expoFactor;
  return curved * (value >= 0 ? 1 : -1);
}

/*======================== 摇杆数据处理 ========================*/
function processJoystickInput() {
  // 发送原始值，后端统一完成映射（对齐SBUS/MAVLink模式，避免双重映射）
  // 油门：rawY∈[-100,+100]，后端 processThrottle: (raw+100)/(2*RAW_MAX)*100 → 0~100%
  // 姿态轴：归一化到[-1,1]做指数曲线后还原×100，后端除以RAW_MAX得[-1,1]
  currentValues.throttle = leftStick.rawY;
  currentValues.yaw   = applyCurve(leftStick.rawX  / 100) * 100;  // 右推=顺时针，与MAVLink一致
  currentValues.pitch = applyCurve(rightStick.rawY / 100) * 100;  // 上推=前进，与MAVLink一致
  currentValues.roll  = applyCurve(rightStick.rawX / 100) * 100;  // 右推=右滚，与MAVLink一致
  leftStick.x  = currentValues.yaw;
  leftStick.y  = leftStick.rawY;
  rightStick.x = currentValues.roll;
  rightStick.y = currentValues.pitch;
}

function hasSignificantChange(nv) {
  return Math.abs(nv.throttle - lastSentValues.throttle) > MIN_CHANGE_THRESHOLD ||
         Math.abs(nv.roll     - lastSentValues.roll)     > MIN_CHANGE_THRESHOLD ||
         Math.abs(nv.pitch    - lastSentValues.pitch)    > MIN_CHANGE_THRESHOLD ||
         Math.abs(nv.yaw      - lastSentValues.yaw)      > MIN_CHANGE_THRESHOLD;
}

function checkAndSendChanges() {
  const now = performance.now();
  // 有变化立即发；或超过强制重发间隔时也发一次（保持飞控侧数据新鲜，避免超时断连）
  if (hasSignificantChange(currentValues) || (now - lastForceSentTime >= FORCE_SEND_INTERVAL)) {
    sendJoystickData();
    lastForceSentTime = now;
  }
  for (let i = 0; i < buttonStates.length; i++) {
    if (buttonStates[i] !== lastButtonStates[i]) {
      sendButtonData(i, buttonStates[i]);
      lastButtonStates[i] = buttonStates[i];
    }
  }
}

/*======================== 数据发送函数 ========================*/
function sendJoystickData() {
  sendToESP('/web_rc', { t:1, th:Math.round(currentValues.throttle), r:Math.round(currentValues.roll),
    p:Math.round(currentValues.pitch), y:Math.round(currentValues.yaw), ts:performance.now() });
  lastSentValues = {...currentValues};
  packetStats.sent++;
}

function sendButtonData(buttonIndex, state) {
  sendToESP('/web_rc', { t:2, b:buttonIndex, s:state ? 1 : 0, ts:performance.now() });
}

/*======================== 显示更新 ========================*/
function updateDisplayAll() {
  document.getElementById('left-y').textContent  = Math.round((currentValues.throttle + 100) / 2);
  document.getElementById('left-x').textContent  = Math.round(leftStick.x);
  document.getElementById('right-x').textContent = Math.round(rightStick.x);
  document.getElementById('right-y').textContent = Math.round(rightStick.y);
}

/*======================== Pointer Events 处理 ========================*/
function handlePointerStart(e, side) {
  touches.set(e.pointerId, side);
  document.getElementById(`joystick-${side}`).classList.add('active');
  updateJoystickPosition(side, e.clientX, e.clientY);
}

function handlePointerMove(e, side) {
  if (touches.get(e.pointerId) === side) updateJoystickPosition(side, e.clientX, e.clientY);
}

function handlePointerEnd(e, side) {
  if (touches.get(e.pointerId) !== side) return;
  touches.delete(e.pointerId);
  const knob     = document.getElementById(`knob-${side}`);
  const joystick = document.getElementById(`joystick-${side}`);
  joystick.classList.remove('active');
  // 计算归位目标：左摇杆Y轴非ALTHOLD时归底，其他归中
  const targetRawY = (side === 'left' && currentFlightMode !== 3) ? -100 : 0;
  const radius = joystick.getBoundingClientRect().width / 2 - 10;
  const targetDy = -targetRawY / 100 * radius;
  knob.style.transition = 'transform 0.2s ease-out';
  knob.style.transform  = `translate(calc(-50% + 0px), calc(-50% + ${targetDy}px))`;
  setTimeout(() => { knob.style.transition = ''; }, 200);
  if (side === 'left')  leftStick  = {x:0, y:0, rawX:0, rawY: targetRawY};
  else                  rightStick = {x:0, y:0, rawX:0, rawY:0};
  processJoystickInput();
  sendJoystickData();
}

function updateJoystickPosition(side, clientX, clientY) {
  const joystick = document.getElementById(`joystick-${side}`);
  const knob     = document.getElementById(`knob-${side}`);
  const rect     = joystick.getBoundingClientRect();
  const cx = rect.width / 2, cy = rect.height / 2;
  const radius = cx - 10;
  let dx = (clientX - rect.left) - cx;
  let dy = (clientY - rect.top)  - cy;
  const dist = Math.sqrt(dx*dx + dy*dy);
  if (dist > radius) { dx = dx/dist*radius; dy = dy/dist*radius; }
  knob.style.transform = `translate(calc(-50% + ${dx}px), calc(-50% + ${dy}px))`;
  if (side === 'left')  { leftStick.rawX  =  dx/radius*100; leftStick.rawY  = -dy/radius*100; }
  else                  { rightStick.rawX =  dx/radius*100; rightStick.rawY = -dy/radius*100; }
}

/*======================== 网络处理 ========================*/
function sendToESP(url, data) {
  const t0 = performance.now();
  fetch(url, { method:'POST', headers:{'Content-Type':'application/json'}, body:JSON.stringify(data) })
    .then(r => { if (!r.ok) throw new Error(); updateLatency(performance.now() - t0); return r.json(); })
    .then(resp => {
      consecutiveFails = 0;
      updateConnectionStatus(true);
      const names = ['直控','特技','自稳','定高','自动'];

      // 模式切换结果
      if (resp.m !== undefined) {
        if (resp.m !== currentFlightMode) {
          if (!resp.warn) showToast('✅ 已切换：' + (names[resp.m] || '未知'));
          const leftTouched = [...touches.values()].includes('left');
          if (!leftTouched) resetLeftStick(resp.m === 3 ? 0 : -100);
        }
        currentFlightMode = resp.m;
        document.getElementById('flight-mode').textContent = names[resp.m] || '自稳';
      }

      // ARM 状态更新 + 合并按钮切换 + 结果 toast
      if (resp.arm !== undefined) {
        armed = !!resp.arm;
        updateArmButton();
        const el   = document.getElementById('armed-status');
        const item = document.getElementById('armed-status-item');
        el.textContent = armed ? '已解锁' : '已上锁';
        item.style.background = armed ? 'rgba(0,255,136,0.15)' : 'rgba(255,51,51,0.15)';
        el.style.color = armed ? '#00ff88' : '#ff6666';
        if (!resp.warn) {
          if (lastPressedButton === 'arm')
            showToast(armed ? '✅ 已解锁' : '❌ 解锁失败');
          else if (lastPressedButton === 'disarm')
            showToast(armed ? '⚠️ 上锁失败' : '🔒 已上锁');
          else if (lastPressedButton === 'estop')
            showToast('🛑 电机已停止');
        }
      }

      // 后端警告——最后处理，保证覆盖前面的 toast
      if (resp.warn) showToast('⚠️ ' + resp.warn);

      lastPressedButton = -1; // 清空，避免摇杆包轮询触发
    })
    .catch(() => {
      if (++consecutiveFails >= 3) updateConnectionStatus(false);
    });
}

function updateLatency(latency) {
  latencyHistory[latencyIndex] = latency;
  latencyIndex = (latencyIndex + 1) % latencyHistory.length;
  const avg = latencyHistory.reduce((a,b)=>a+b) / latencyHistory.length;
  document.getElementById('latency').textContent = Math.round(avg) + 'ms';
  const dot = document.querySelector('.status-dot');
  dot.className = avg > 200 ? 'status-dot warning' : avg > 100 ? 'status-dot warning' : 'status-dot connected';
}

function updateNetworkStatus() {
  const lr = packetStats.sent > 0 ? (packetStats.lost/packetStats.sent*100).toFixed(1) : '0';
  document.getElementById('packet-loss').textContent = lr + '%';
  fetch('/web_rc/status').then(r=>r.json()).then(d => {
    updateBatteryIndicator(parseFloat(d.voltage));
  }).catch(()=>{ updateBatteryIndicator(NaN); });
}

/*======================== 头部电压指示（分级 + 低电提示） ========================*/
// 阈值与 battery.ino 保持一致：L1=3.5 偏低 / L2=3.3 低电 / L3=3.0 危急 / <0.5 未接电池
function updateBatteryIndicator(v) {
  const item = document.getElementById('volt-item');
  const val  = document.getElementById('battery');
  const ico  = document.getElementById('volt-ico');
  const warn = document.getElementById('volt-warn');
  item.classList.remove('volt-ok','volt-low','volt-crit','volt-absent');
  if (!(v > 0.5)) {
    val.textContent = '-'; ico.textContent = '🔋'; warn.textContent = '';
    item.classList.add('volt-absent'); item.title = '未接电池';
    return;
  }
  val.textContent = v.toFixed(2) + 'V';
  if (v < 3.0)      { item.classList.add('volt-crit'); ico.textContent='⚠'; warn.textContent='危急'; item.title='电压危急 '+v.toFixed(2)+'V，自动降落'; }
  else if (v < 3.3) { item.classList.add('volt-crit'); ico.textContent='⚠'; warn.textContent='低电'; item.title='低电 '+v.toFixed(2)+'V'; }
  else if (v < 3.5) { item.classList.add('volt-low');  ico.textContent='🔋'; warn.textContent='偏低'; item.title='电压偏低 '+v.toFixed(2)+'V'; }
  else              { item.classList.add('volt-ok');   ico.textContent='🔋'; warn.textContent='';     item.title='电池电压 '+v.toFixed(2)+'V'; }
}

function updateConnectionStatus(connected) {
  connectionOk = connected;
  const dot  = document.getElementById('status-dot');
  const text = document.getElementById('connection-text');
  if (connected) { dot.className='status-dot connected'; text.textContent='已连接'; text.style.color='#0f8'; }
  else           { dot.className='status-dot disconnected'; text.textContent='连接断开'; text.style.color='#f33'; }
}
/*======================== 油门位置重置 ========================*/
function resetLeftStick(targetRawY) {
  const knob     = document.getElementById('knob-left');
  const joystick = document.getElementById('joystick-left');
  const rect     = joystick.getBoundingClientRect();
  if (rect.width === 0) return;
  const radius = rect.width / 2 - 10;
  const dy = -targetRawY / 100 * radius;
  knob.style.transition = 'transform 0.3s ease-out';
  knob.style.transform  = `translate(calc(-50% + 0px), calc(-50% + ${dy}px))`;
  setTimeout(() => { knob.style.transition = ''; }, 300);
  leftStick = {x:0, y:0, rawX:0, rawY: targetRawY};
  processJoystickInput();
  sendJoystickData();
}
/*======================== 按钮处理 ========================*/
// 解锁/上锁合并按钮：随 armed 状态切换图标/文字/颜色
function updateArmButton() {
  const cfg = buttonConfigs[0];
  cfg.icon  = armed ? '🔒' : '🔓';
  cfg.label = armed ? '上锁' : '解锁';
  cfg.color = armed ? '#ff3333' : '#00ff88';
  cfg.desc  = armed ? '锁定电机' : '解锁电机';
  const btn = document.getElementById('btn-0');
  if (!btn) return;
  btn.innerHTML = `<div class="button-icon">${cfg.icon}</div><div>${cfg.label}</div>`;
  btn.style.border = `2px solid ${cfg.color}55`;
  btn.title = cfg.desc;
}

function refreshPage() {
  showToast('⟳ 正在刷新页面...');
  setTimeout(() => location.reload(), 150);
}

// 发送协议位脉冲（state1→state0），token 用于响应回来时判断结果 toast
function pressProtocol(bit, token, midToast) {
  showToast(midToast);
  sendButtonData(bit, 1);
  setTimeout(() => {
    lastPressedButton = token; // 在 state=0 发出前标记，确保用 state=0 的响应判断结果
    sendButtonData(bit, 0);
  }, 100);
  if (navigator.vibrate) navigator.vibrate(30);
}

function handleButton(idx) {
  const cfg = buttonConfigs[idx];
  if (!cfg) return;
  switch (cfg.kind) {
    case 'console': toggleConsole(); return;
    case 'refresh': refreshPage(); return;
    case 'mode': {
      // 模式循环：自稳(2)→特技(1)→定高(3)→自稳；结果依赖后端 resp.m 确认
      let nextBit;
      if (currentFlightMode === 2)      nextBit = 7; // STAB→ACRO
      else if (currentFlightMode === 1) nextBit = 8; // ACRO→ALTHOLD
      else                              nextBit = 6; // 其他→STAB
      lastPressedButton = 'mode';
      sendButtonData(nextBit, 1);
      setTimeout(() => sendButtonData(nextBit, 0), 100);
      if (navigator.vibrate) navigator.vibrate(30);
      return;
    }
    case 'estop': pressProtocol(2, 'estop', '🛑 急停指令发送中...'); return;
    case 'arm': {
      const arming = !armed;             // 上锁态→发解锁；解锁态→发上锁
      pressProtocol(arming ? 0 : 1, arming ? 'arm' : 'disarm',
                    arming ? '🔓 解锁中...' : '🔒 上锁中...');
      return;
    }
  }
}

/*======================== Toast 提示 ========================*/
function showToast(msg) {
  let t = document.getElementById('toast-msg');
  if (!t) {
    t = document.createElement('div');
    t.id = 'toast-msg';
    t.style.cssText = 'position:fixed;top:50%;left:50%;transform:translate(-50%,-50%);background:rgba(0,0,0,.85);color:#fff;padding:12px 20px;border-radius:10px;font-size:14px;z-index:9999;pointer-events:none;text-align:center;max-width:80vw;border:1px solid rgba(255,255,255,.2);transition:opacity .3s';
    document.body.appendChild(t);
  }
  t.textContent = msg; t.style.opacity = '1';
  clearTimeout(t._timer);
  t._timer = setTimeout(() => { t.style.opacity = '0'; }, 2000);
}

/*======================== 调试控制台 ========================*/
function toggleConsole() {
  const panel = document.getElementById('console-panel');
  const btn   = document.getElementById('btn-5');
  const open  = panel.style.display === 'none';
  consolePanelOpen = open;
  panel.style.display = open ? 'flex' : 'none';
  if (open) { panel.style.flexDirection = 'column'; }
  if (btn) { open ? btn.classList.add('active') : btn.classList.remove('active'); }
  if (open) {
    document.getElementById('console-output').innerHTML = '';
    consoleLastTotal = 0;
    fetch('/console/enable', {method:'POST'}).catch(()=>{});
    fetchConsoleLogs();
  } else {
    fetch('/console/disable', {method:'POST'}).catch(()=>{});
    clearTimeout(consolePollingTimer);
    consolePollingTimer = null;
  }
}

function scheduleConsolePoll(delayMs) {
  if (!consolePanelOpen) return;
  clearTimeout(consolePollingTimer);
  consolePollingTimer = setTimeout(fetchConsoleLogs, delayMs);
}

function fetchConsoleLogs() {
  if (!consolePanelOpen) return;
  if (consoleFetchInFlight) {
    scheduleConsolePoll(CONSOLE_CATCHUP_POLL_MS);
    return;
  }

  consoleFetchInFlight = true;
  fetch('/console?since=' + consoleLastTotal + '&limit=' + CONSOLE_PAGE_LIMIT).then(r=>r.json()).then(data => {
    const out = document.getElementById('console-output');
    if (data.lines && data.lines.length > 0) {
      const frag = document.createDocumentFragment();
      data.lines.forEach(l => {
        const div = document.createElement('div');
        div.textContent = l;
        frag.appendChild(div);
      });
      out.appendChild(frag);
      out.scrollTop = out.scrollHeight;
      // 限制 DOM 行数，避免长时间运行内存泄漏
      while (out.children.length > 200) out.removeChild(out.firstChild);
    }

    if (typeof data.next === 'number') consoleLastTotal = data.next;
    else if (typeof data.total === 'number') consoleLastTotal = data.total;

    scheduleConsolePoll(data.has_more ? CONSOLE_CATCHUP_POLL_MS : CONSOLE_BASE_POLL_MS);
  }).catch(()=>{
    scheduleConsolePoll(CONSOLE_BASE_POLL_MS);
  }).finally(() => {
    consoleFetchInFlight = false;
  });
}

function sendConsoleCmd() {
  const input = document.getElementById('console-input');
  const cmd = input.value.trim();
  if (!cmd) return;
  input.value = '';
  fetch('/console/cmd', {method:'POST', headers:{'Content-Type':'text/plain'}, body:cmd})
    .then(r => r.json())
    .then(resp => {
      if (!resp.ok) {
        if (resp.e === 'queue full') showToast('⚠️ 命令队列已满，请稍后重试');
        return;
      }
      fetchConsoleLogs();
    }).catch(()=>{});
}

// 回车发送 + ↑/↓ 命令历史
(function(){
  const cmdHistory = [];
  let historyIdx   = -1;
  document.getElementById('console-input').addEventListener('keydown', function(e) {
    if (e.key === 'Enter') {
      e.preventDefault();
      const v = this.value.trim();
      if (v) { cmdHistory.unshift(v); if (cmdHistory.length > 20) cmdHistory.pop(); }
      sendConsoleCmd();
      historyIdx = -1;
    } else if (e.key === 'ArrowUp') {
      e.preventDefault();
      if (historyIdx < cmdHistory.length - 1) { historyIdx++; this.value = cmdHistory[historyIdx]; }
    } else if (e.key === 'ArrowDown') {
      e.preventDefault();
      if (historyIdx > 0) { historyIdx--; this.value = cmdHistory[historyIdx]; }
      else { historyIdx = -1; this.value = ''; }
    }
  });
})();

/*======================== 事件绑定 ========================*/
document.addEventListener('DOMContentLoaded', init);
document.addEventListener('contextmenu', e => e.preventDefault());

// 心跳：2000ms，连续3次失败才判定断连
setInterval(() => {
  if (connectionOk) sendToESP('/web_rc/heartbeat', {t:4, ts:performance.now()});
}, 2000);
</script>
</body>
</html>
)rawliteral";

#endif
