
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12082.9 | 0.160109 | 4064.53ms | 461466 | 80 | 272057 | 36422.4 | 0.280357 | 1(Win) | true |
| simdjson (reflection) | 7209.74 | 0.681842 | 5684.57ms | 461466 | 320 | 5.54317e+07 | 61040.8 | 0.124662 | 2(Loss) | true |
| Glaze | 2391.78 | 0.325061 | 5239.13ms | 461466 | 40 | 1.43095e+07 | 184000 | 0.912182 | 3(Loss) | true |
