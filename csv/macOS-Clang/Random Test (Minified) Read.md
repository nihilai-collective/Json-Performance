
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1192.64 | 0.422815 | 9611.53ms | 461466 | 320 | 7.78958e+08 | 369004 | 0.733311 | 1(Win) | true |
| Jsonifier (two-stage) | 953.893 | 0.263452 | 5875.2ms | 461466 | 320 | 4.72753e+08 | 461360 | 0.937854 | 2(Loss) | true |
| Glaze | 693.701 | 0.343509 | 8030.57ms | 461466 | 640 | 3.03943e+09 | 634406 | 0.278957 | 3(Loss) | true |
| simdjson (ondemand) | 520.651 | 0.935312 | 5142.51ms | 461466 | 30 | 1.87508e+09 | 845265 | 1.49795 | 4(Loss) | true |
