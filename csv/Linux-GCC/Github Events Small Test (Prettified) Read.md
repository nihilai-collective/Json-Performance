
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2288.35 | 0.15888 | 92.6105ms | 2158 | 40 | 81.6692 | 899.35 | 0.109458 | 1.04932 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2282.5 | 0.0731642 | 93.7027ms | 2158 | 640 | 278.521 | 901.655 | 0.286927 | 1.05151 | 1(Tie) | true |
| Glaze | 1995.52 | 0.113534 | 103.697ms | 2158 | 40 | 54.8404 | 1031.33 | 0.339024 | 1.20719 | 3(Loss) | true |
| Jsonifier (two-stage) | 1974.58 | 0.0598445 | 108.24ms | 2158 | 320 | 124.495 | 1042.26 | 0.258519 | 1.22112 | 4(Loss) | true |
| simdjson (ondemand) | 1590.29 | 0.179593 | 132.404ms | 2158 | 80 | 432.136 | 1294.12 | 0.16835 | 1.52418 | 5(Loss) | true |
