
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1761.22 | 0.100885 | 964.695ms | 4630 | 640 | 4094.16 | 2507.07 | 0.0338926 | 2.94099 | 9.7797 | 0.886394 | 0.00120714 | 2.56479e-05 | 7.42441e-06 | 1(Win) | true |
| simdjson (reflection) | 1719.61 | 0.0695586 | 969.318ms | 4630 | 4890 | 15599.6 | 2567.74 | 0.224147 | 3.02959 | 9.95313 | 0.597193 | 0.000235593 | 6.0908e-05 | 1.92132e-05 | 2(Loss) | true |
| Glaze | 1490.53 | 0.157829 | 1017.24ms | 4630 | 160 | 3497.61 | 2962.38 | 0.0396799 | 3.50331 | 9.98812 | 0.716199 | 0.000215983 | 3.7797e-05 | 0 | 3(Loss) | true |
