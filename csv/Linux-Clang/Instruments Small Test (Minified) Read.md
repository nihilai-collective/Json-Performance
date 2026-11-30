
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2463.32 | 0.32475 | 914.532ms | 4669 | 1280 | 44107.7 | 1807.6 | 0.0134397 | 2.08981 | 7.93553 | 1.5922 | 0.00110352 | 5.78952e-05 | 1.67327e-05 | 1(Win) | true |
| Glaze | 2085.43 | 0.147368 | 954.076ms | 4669 | 80 | 792.053 | 2135.15 | 0.0409639 | 2.47083 | 10.1167 | 1.80274 | 0.000920968 | 2.67723e-05 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1916.11 | 0.209021 | 970.497ms | 4669 | 1280 | 30199.4 | 2323.83 | 0.0434884 | 2.68432 | 11.3688 | 1.95438 | 0.00129745 | 4.66842e-05 | 8.53368e-06 | 3(Loss) | true |
| simdjson (ondemand) | 643.681 | 0.165942 | 1440.98ms | 4669 | 2560 | 337334 | 6917.57 | 0.00434262 | 7.85118 | 31.5965 | 4.52067 | 0.00346693 | 8.28269e-05 | 2.39278e-05 | 4(Loss) | true |
