
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 617.639 | 0.0660215 | 998.564ms | 1811 | 4890 | 16666.6 | 2796.3 | 0.237333 | 8.3362 | 35.9834 | 7.44727 | 0.00116308 | 0.000128278 | 4.64103e-05 | 1(Win) | true |
| simdjson (ondemand) | 454.134 | 0.186614 | 1102.18ms | 1811 | 80 | 4029.49 | 3803.07 | 0.0289323 | 11.4649 | 58.2435 | 11.2082 | 0.000552181 | 5.52181e-05 | 0 | 2(Loss) | true |
