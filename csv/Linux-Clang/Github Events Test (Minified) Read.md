
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1322 | 0.0915929 | 4561.9ms | 53331 | 320 | 397347 | 38472.3 | 0.276913 | 3.82559 | 13.259 | 2.59242 | 0.013098 | 1.92782e-05 | 7.9691e-06 | 1(Win) | true |
| simdjson (ondemand) | 1014.12 | 0.0230854 | 5735.98ms | 53331 | 4890 | 655492 | 50152.4 | 0.0416827 | 5.02276 | 18.8058 | 3.48422 | 0.018641 | 2.80495e-05 | 1.46057e-05 | 2(Loss) | true |
