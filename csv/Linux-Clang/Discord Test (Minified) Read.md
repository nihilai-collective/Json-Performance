
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1385.24 | 0.0270103 | 4617.94ms | 56369 | 2560 | 281274 | 38807.5 | 0.0926511 | 3.64942 | 15.508 | 2.96227 | 0.0075792 | 4.45724e-05 | 3.13989e-05 | 1(Win) | true |
| simdjson (ondemand) | 1230.44 | 0.0334477 | 5109.82ms | 56369 | 4890 | 1.04424e+06 | 43689.7 | 0.0967339 | 4.11611 | 16.9453 | 2.83658 | 0.0099346 | 8.22037e-05 | 5.84848e-05 | 2(Loss) | true |
