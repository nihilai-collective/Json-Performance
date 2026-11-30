
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1319.99 | 0.0294309 | 4601.68ms | 53331 | 4890 | 628832 | 38530.9 | 0.028099 | 3.83127 | 13.3908 | 2.60989 | 0.0126416 | 9.63577e-05 | 5.64519e-05 | 1(Win) | true |
| simdjson (ondemand) | 1036.62 | 0.119252 | 5635.55ms | 53331 | 160 | 547737 | 49063.6 | 0.0672156 | 4.8772 | 17.7359 | 3.48602 | 0.0188801 | 9.41057e-05 | 6.9378e-05 | 2(Loss) | true |
