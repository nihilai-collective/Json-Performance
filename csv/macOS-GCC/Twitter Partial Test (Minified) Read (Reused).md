
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5369.03 | 0.0958885 | 8705.35ms | 466906 | 4890 | 3.0925e+07 | 82934.2 | 0.839874 | 1(Win) | true |
| Jsonifier (two-stage) | 4780.04 | 0.304525 | 5086.6ms | 466906 | 640 | 5.15018e+07 | 93153.2 | 0.439482 | 2(Loss) | true |
| simdjson (reflection) | 4268.43 | 0.142665 | 5749.06ms | 466906 | 320 | 7.08775e+06 | 104318 | 0.142844 | 3(Loss) | true |
| simdjson (ondemand) | 3933.66 | 0.0858692 | 6542.42ms | 466906 | 2560 | 2.41869e+07 | 113196 | 1.85431 | 4(Loss) | true |
| Glaze | 2595.36 | 0.13014 | 8978.49ms | 466906 | 160 | 7.97633e+06 | 171566 | 0.0494025 | 5(Loss) | true |
