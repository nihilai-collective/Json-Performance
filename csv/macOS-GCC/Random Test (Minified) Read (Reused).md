
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1721.25 | 0.155725 | 9199.44ms | 461466 | 320 | 5.07294e+07 | 255680 | 0.128121 | 1(Win) | true |
| Jsonifier (two-stage) | 1144.73 | 0.390146 | 6103.62ms | 461466 | 640 | 1.43982e+09 | 384448 | 0.631906 | 2(Loss) | true |
| Glaze | 998.197 | 0.565783 | 7354.55ms | 461466 | 40 | 2.4889e+08 | 440883 | 3.73034 | 3(Loss) | true |
| simdjson (ondemand) | 847.008 | 0.30568 | 7933.63ms | 461466 | 640 | 1.61443e+09 | 519580 | 0.802546 | 4(Loss) | true |
| simdjson (reflection) | 827.976 | 0.669489 | 8243.33ms | 461466 | 160 | 2.02606e+09 | 531523 | 0.00120407 | 5(Loss) | true |
