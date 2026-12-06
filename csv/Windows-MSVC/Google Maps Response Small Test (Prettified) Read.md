
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1972.12 | 0.168415 | 467.514ms | 9378 | 40 | 2333.33 | 4535 | 0.110375 | 1.24531 | 1(Win) | true |
| Jsonifier (two-stage) | 1902 | 0.402736 | 489.846ms | 9378 | 320 | 114760 | 4702.19 | 0.245293 | 1.29259 | 2(Loss) | true |
| Glaze | 1306.22 | 0.958352 | 699.587ms | 9378 | 320 | 1.3778e+06 | 6846.88 | 0.2731 | 1.88587 | 3(Loss) | true |
| simdjson (ondemand) | 1164.15 | 0.146553 | 823.034ms | 9378 | 40 | 5070.51 | 7682.5 | 0.010846 | 2.12078 | 4(Loss) | true |
