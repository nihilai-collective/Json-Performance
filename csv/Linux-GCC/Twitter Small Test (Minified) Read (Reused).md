
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3078.38 | 0.169187 | 814.64ms | 2889 | 4890 | 11212.2 | 895.005 | 0.210013 | 1.74265 | 5.35038 | 0.850831 | 0.000696103 | 5.16733e-05 | 2.4067e-05 | 1(Win) | true |
| Glaze | 2599.11 | 0.0943036 | 829.101ms | 2889 | 160 | 159.891 | 1060.04 | 0.17833 | 2.05605 | 8.32399 | 1.40222 | 0.000346141 | 4.54309e-05 | 8.65351e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2317.99 | 0.106643 | 842.594ms | 2889 | 1280 | 2056.6 | 1188.6 | 0.0377424 | 2.29203 | 7.80097 | 1.07823 | 0.000350467 | 3.1369e-05 | 5.40845e-06 | 3(Loss) | true |
| simdjson (reflection) | 2182.78 | 0.117558 | 851.249ms | 2889 | 640 | 1409.16 | 1262.23 | 0.071128 | 2.42229 | 8.66944 | 1.15853 | 0.000352631 | 4.38084e-05 | 9.19436e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1457.69 | 0.114246 | 919.173ms | 2889 | 640 | 2984.22 | 1890.09 | 0.387639 | 3.61036 | 11.5839 | 2.3008 | 0.000351008 | 7.73408e-05 | 2.4338e-05 | 5(Loss) | true |
