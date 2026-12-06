
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1279.55 | 0.894338 | 6383.94ms | 631514 | 160 | 2.83516e+09 | 470682 | 0.966675 | 1.93466 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1278.01 | 2.52388 | 6204.32ms | 631514 | 30 | 4.24382e+09 | 471247 | 2.16287 | 1.937 | 1(Tie) | true |
| Glaze | 1209.76 | 0.679839 | 6833.19ms | 631514 | 320 | 3.66545e+09 | 497832 | 0.702164 | 2.04634 | 3(Loss) | true |
| simdjson (ondemand) | 1174.21 | 0.443073 | 6573.24ms | 631514 | 640 | 3.30524e+09 | 512905 | 0.0349846 | 2.10827 | 4(Loss) | true |
