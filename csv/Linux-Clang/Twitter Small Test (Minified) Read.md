
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2003.72 | 0.184098 | 861.665ms | 2889 | 1280 | 8202.16 | 1375.03 | 0.0889411 | 2.59226 | 9.4486 | 1.65698 | 0.000987853 | 5.21915e-05 | 8.65351e-06 | 1(Win) | true |
| simdjson (ondemand) | 1986.5 | 0.0462862 | 863.73ms | 2889 | 320 | 131.878 | 1386.94 | 0.0571974 | 2.62176 | 9.86362 | 1.53859 | 0.000348304 | 4.54309e-05 | 3.24507e-06 | 2(Loss) | true |
