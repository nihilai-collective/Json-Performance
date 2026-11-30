
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5379.41 | 0.0954983 | 8830.66ms | 466906 | 4890 | 3.05555e+07 | 82774.1 | 0.00493051 | 1(Win) | true |
| Jsonifier (two-stage) | 4761.65 | 0.237067 | 9180.85ms | 466906 | 2560 | 1.25814e+08 | 93513 | 1.49745 | 2(Loss) | true |
| simdjson (ondemand) | 4141.95 | 0.276726 | 5907.1ms | 466906 | 80 | 7.08012e+06 | 107504 | 0.0505772 | 3(Loss) | true |
| simdjson (reflection) | 3897.93 | 0.402141 | 5936.96ms | 466906 | 1280 | 2.70121e+08 | 114234 | 0.192915 | 4(Loss) | true |
| Glaze | 2364.55 | 0.161573 | 9368.77ms | 466906 | 2560 | 2.36994e+08 | 188313 | 0.0451173 | 5(Loss) | true |
