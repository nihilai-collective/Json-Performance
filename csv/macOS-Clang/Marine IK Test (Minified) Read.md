
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 686.778 | 0.104513 | 8107.09ms | 1834197 | 30 | 2.12581e+08 | 2.54701e+06 | 0.0361353 | 1(Win) | true |
| Jsonifier (two-stage) | 631.634 | 0.0978328 | 8818.2ms | 1834197 | 30 | 2.20217e+08 | 2.76937e+06 | 0.0598418 | 2(Loss) | true |
| Glaze | 488.323 | 0.1063 | 5520.85ms | 1834197 | 80 | 1.15993e+09 | 3.58211e+06 | 0.164394 | 3(Loss) | true |
| simdjson (ondemand) | 427.438 | 0.0820423 | 6304.12ms | 1834197 | 30 | 3.38176e+08 | 4.09235e+06 | 4.2226 | 4(Loss) | true |
