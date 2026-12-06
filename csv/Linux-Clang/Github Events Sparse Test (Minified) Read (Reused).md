
----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8676.19 | 0.0467458 | 1323.79ms | 53331 | 320 | 2402.9 | 5862.07 | 0.0053839 | 0.587111 | 2.74921 | 0.38081 | 0.000681358 | 3.69157e-06 | 1.46491e-06 | 1(Win) | true |
| simdjson (ondemand) | 7154.5 | 0.040588 | 1444.33ms | 53331 | 1280 | 10656.3 | 7108.87 | 0.0954979 | 0.72437 | 3.18638 | 0.379798 | 0.00109098 | 8.90664e-06 | 5.47876e-06 | 2(Loss) | true |
