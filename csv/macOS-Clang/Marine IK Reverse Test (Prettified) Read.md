
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1972.06 | 0.13489 | 5449.4ms | 7351818 | 30 | 6.89968e+08 | 3.55529e+06 | 0.0500946 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 1941.58 | 0.599296 | 5553.33ms | 7351818 | 30 | 1.40502e+10 | 3.6111e+06 | 5.64555 | -(Loss) | false |
| Glaze | 1525.26 | 0.738129 | 6948.33ms | 7351818 | 30 | 3.45371e+10 | 4.59674e+06 | 1.11665 | 3(Loss) | true |
| simdjson (ondemand) | 1348.54 | 0.41053 | 7759.28ms | 7351818 | 80 | 3.64453e+10 | 5.19913e+06 | 2.17042 | 4(Loss) | true |
