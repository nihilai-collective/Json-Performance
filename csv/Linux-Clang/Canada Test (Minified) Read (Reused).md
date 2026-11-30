
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 985.825 | 0.170285 | 8179.31ms | 2251027 | 40 | 5.50017e+08 | 2.17762e+06 | 0.561197 | 2.51135 | 1(Win) | true |
| Jsonifier (two-stage) | 907.164 | 0.109425 | 8647.96ms | 2251027 | 80 | 5.36427e+08 | 2.36644e+06 | 0.856487 | 2.72912 | 2(Loss) | true |
| Glaze | 875.554 | 0.150351 | 9138.03ms | 2251027 | 40 | 5.4359e+08 | 2.45187e+06 | 0.255074 | 2.82759 | 3(Loss) | true |
| simdjson (ondemand) | 831.224 | 0.340182 | 9492.47ms | 2251027 | 30 | 2.31564e+09 | 2.58263e+06 | 1.49789 | 2.97817 | 4(Loss) | true |
