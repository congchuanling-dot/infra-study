(function () {
  var rootStyle = getComputedStyle(document.documentElement);
  function v(name) { return rootStyle.getPropertyValue(name).trim(); }

  var bg = v('--bg');
  var bg2 = v('--bg2');
  var ink = v('--ink');
  var muted = v('--muted');
  var rule = v('--rule');
  var accent = v('--accent');
  var accent2 = v('--accent2');
  var soft = v('--accent-soft');
  var soft2 = v('--accent2-soft');
  var font = v('--font');
  var fontHead = v('--font-head');

  // --- Mermaid diagrams ---
  if (window.mermaid) {
    mermaid.initialize({
      startOnLoad: false,
      securityLevel: 'loose',
      theme: 'base',
      fontFamily: font,
      themeVariables: {
        primaryColor: bg2,
        primaryTextColor: ink,
        primaryBorderColor: accent,
        lineColor: muted,
        secondaryColor: soft,
        tertiaryColor: soft2,
        clusterBkg: 'rgba(255, 255, 255, 0.55)',
        clusterBorder: accent,
        fontSize: '14px'
      }
    });
    mermaid.run({ querySelector: '.mermaid' }).catch(function (err) {
      console.error('Mermaid render failed:', err);
    });
  }

  // --- Chart: capability coverage heatmap ---
  var el = document.getElementById('chart-coverage');
  if (el && window.echarts) {
    var chart = echarts.init(el, null, { renderer: 'svg' });
    var caps = ['Linux / Python', 'Transformer 推理', '服务与指标', '模型训练', 'CUDA / 算子', '量化与压缩', '分布式 / 平台'];
    var projs = ['00 环境与基础', '01 TeamServe 可用版', '02 推理优化', '03 LoRA 微调', '04 GPU 算子', '05 可观测上线', '24GB 扩展'];
    var data = [
      // 00：环境、HTTP/SSE、Attention 与 KV Cache
      [0, 0, 2], [1, 0, 2], [2, 0, 1], [3, 0, 0], [4, 0, 0], [5, 0, 0], [6, 0, 0],
      // 01：真实客户端、Java 网关、vLLM 与性能基线
      [0, 1, 1], [1, 1, 2], [2, 1, 2], [3, 1, 0], [4, 1, 0], [5, 1, 0], [6, 1, 0],
      // 02：调用链、调度、prefix cache、量化与容量报告
      [0, 2, 1], [1, 2, 2], [2, 2, 2], [3, 2, 0], [4, 2, 0], [5, 2, 2], [6, 2, 0],
      // 03：LoRA 微调、评测与 adapter 部署
      [0, 3, 1], [1, 3, 1], [2, 3, 1], [3, 3, 2], [4, 3, 0], [5, 3, 1], [6, 3, 0],
      // 04：Triton / CUDA RMSNorm 与 profiler
      [0, 4, 1], [1, 4, 1], [2, 4, 1], [3, 4, 0], [4, 4, 2], [5, 4, 1], [6, 4, 0],
      // 05：监控、告警、故障演练与 Compose 部署
      [0, 5, 1], [1, 5, 0], [2, 5, 2], [3, 5, 0], [4, 5, 0], [5, 5, 0], [6, 5, 2],
      // 24GB：7B 基线、K8s 与双卡 TP
      [0, 6, 1], [1, 6, 1], [2, 6, 2], [3, 6, 0], [4, 6, 0], [5, 6, 0], [6, 6, 2]
    ];
    var levelText = { 0: '未涉及', 1: '覆盖', 2: '重点' };

    chart.setOption({
      animation: false,
      tooltip: {
        appendToBody: true,
        formatter: function (p) {
          var val = p.value[2];
          return projs[p.value[1]] + ' × ' + caps[p.value[0]] + '：' + levelText[val];
        }
      },
      grid: { left: 150, right: 24, top: 16, bottom: 72 },
      xAxis: {
        type: 'category',
        data: caps,
        axisLabel: { color: muted, fontSize: 12, interval: 0, fontFamily: font },
        axisLine: { lineStyle: { color: rule } },
        axisTick: { show: false },
        splitArea: { show: false }
      },
      yAxis: {
        type: 'category',
        data: projs,
        axisLabel: { color: ink, fontSize: 12, fontFamily: font },
        axisLine: { lineStyle: { color: rule } },
        axisTick: { show: false },
        splitArea: { show: false }
      },
      visualMap: {
        type: 'piecewise',
        orient: 'horizontal',
        left: 'center',
        bottom: 8,
        itemWidth: 14,
        itemHeight: 14,
        itemGap: 18,
        textStyle: { color: muted, fontSize: 12, fontFamily: font },
        pieces: [
          { value: 0, label: '未涉及', color: bg2 },
          { value: 1, label: '覆盖', color: accent + '38' },
          { value: 2, label: '重点', color: accent + 'a6' }
        ],
        outOfRange: { color: 'transparent' }
      },
      series: [{
        type: 'heatmap',
        data: data,
        label: {
          show: true,
          formatter: function (p) {
            var val = p.value[2];
            return val === 2 ? '重点' : (val === 1 ? '覆盖' : '—');
          },
          color: ink,
          fontSize: 12,
          fontFamily: font
        },
        itemStyle: {
          borderColor: bg2,
          borderWidth: 2,
          borderRadius: 4
        },
        splitArea: { show: false },
        emphasis: { disabled: true }
      }]
    });
    window.addEventListener('resize', function () { chart.resize(); });
  }
})();
