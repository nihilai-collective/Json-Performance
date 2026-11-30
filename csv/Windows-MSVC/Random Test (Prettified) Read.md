
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1290.6 | 0.0744058 | 6876.42ms | 728486 | 160 | 2.5668e+07 | 538306 | 0.118451 | 2.35451 | 1(Win) | true |
| Jsonifier (two-stage) | 1125.5 | 0.133067 | 7853.98ms | 728486 | 320 | 2.15896e+08 | 617272 | 0.0152361 | 2.70023 | 2(Loss) | true |
| Glaze | 982.5 | 0.212627 | 8959.43ms | 728486 | 320 | 7.23379e+08 | 707113 | 0.0753819 | 3.09319 | 3(Loss) | true |
| simdjson (ondemand) | 900.146 | 0.0874109 | 9811.53ms | 728486 | 640 | 2.91292e+08 | 771807 | 0.225893 | 3.37622 | 4(Loss) | true |
