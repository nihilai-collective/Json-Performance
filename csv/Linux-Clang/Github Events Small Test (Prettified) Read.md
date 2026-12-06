
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1530.88 | 0.0550245 | 853.848ms | 2158 | 4890 | 2675.75 | 1344.35 | 0.132628 | 3.47159 | 11.6543 | 2.20714 | 0.000833537 | 0.000149915 | 5.98903e-05 | 1(Win) | true |
| simdjson (ondemand) | 1440.29 | 0.0388152 | 860.284ms | 2158 | 4890 | 1504.22 | 1428.89 | 0.127942 | 3.67626 | 13.4115 | 2.29101 | 0.000630365 | 0.000104808 | 2.65337e-05 | 2(Loss) | true |
