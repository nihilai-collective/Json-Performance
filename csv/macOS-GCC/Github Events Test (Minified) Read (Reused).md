
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2039.41 | 0.349367 | 3176.21ms | 53331 | 2560 | 1.94337e+07 | 24938.8 | 1.89994 | 1(Win) | true |
| Glaze | 1962.53 | 0.204719 | 3496.83ms | 53331 | 30 | 84443.5 | 25915.7 | 0.719189 | 2(Loss) | true |
| Jsonifier (two-stage) | 1869.87 | 0.333182 | 3613.98ms | 53331 | 40 | 328520 | 27200 | 1.19343 | 3(Loss) | true |
| simdjson (ondemand) | 1421.73 | 0.334513 | 4355.34ms | 53331 | 320 | 4.58248e+06 | 35773.6 | 0.398699 | 4(Loss) | true |
| simdjson (reflection) | 1261.17 | 0.739801 | 4989.98ms | 53331 | 640 | 5.6967e+07 | 40328 | 2.46351 | 5(Loss) | true |
