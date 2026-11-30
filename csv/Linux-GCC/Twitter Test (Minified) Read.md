
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2018.6 | 0.121373 | 5854.09ms | 466906 | 40 | 2.86721e+06 | 220586 | 0.0268977 | 2.50263 | 7.25583 | 1.28783 | 0.0104189 | 0.0181322 | 0.000107195 | 1(Win) | true |
| Glaze | 1730.73 | 0.0569037 | 6767.74ms | 466906 | 1280 | 2.7434e+07 | 257276 | 0.0668735 | 2.90917 | 10.4171 | 1.86822 | 0.013238 | 0.0152603 | 0.00011179 | 2(Loss) | true |
| simdjson (reflection) | 1578.75 | 0.238899 | 7391.89ms | 466906 | 160 | 7.26407e+07 | 282043 | 0.395929 | 3.14647 | 10.0999 | 1.51217 | 0.0131396 | 0.0367277 | 0.000263369 | 3(Loss) | true |
| Jsonifier (two-stage) | 1553.38 | 0.0537107 | 7555.71ms | 466906 | 1280 | 3.03414e+07 | 286650 | 0.0718332 | 3.24613 | 9.53843 | 1.49314 | 0.0194922 | 0.0357818 | 0.000186273 | 4(Loss) | true |
| simdjson (ondemand) | 1174.63 | 0.113162 | 9931.46ms | 466906 | 320 | 5.88855e+07 | 379077 | 0.159645 | 4.28115 | 13.0735 | 2.74665 | 0.0122029 | 0.0506248 | 0.000156389 | 5(Loss) | true |
