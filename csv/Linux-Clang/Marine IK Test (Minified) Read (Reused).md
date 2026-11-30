
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 924.354 | 0.221985 | 6594.21ms | 1834197 | 30 | 5.29399e+08 | 1.89238e+06 | 0.0737288 | 5.43346 | 21.9122 | 4.50918 | 0.0259874 | 0.0560519 | 0.00018504 | 1(Win) | true |
| Jsonifier (two-stage) | 810.93 | 0.103025 | 7400.83ms | 1834197 | 160 | 7.90183e+08 | 2.15706e+06 | 0.00202238 | 6.15851 | 27.4153 | 5.37204 | 0.0355472 | 0.119526 | 0.000452112 | 2(Loss) | true |
| Glaze | 755.971 | 0.184378 | 7925.43ms | 1834197 | 40 | 7.28051e+08 | 2.31388e+06 | 0.238021 | 6.57908 | 28.9974 | 5.79359 | 0.0341691 | 0.0586711 | 0.000113796 | 3(Loss) | true |
| simdjson (ondemand) | 646.261 | 0.188412 | 9150.84ms | 1834197 | 30 | 7.80218e+08 | 2.70669e+06 | 0.0586289 | 7.74583 | 33.8388 | 5.52758 | 0.0366264 | 0.11868 | 0.000452405 | 4(Loss) | true |
