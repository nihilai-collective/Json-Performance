
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1079.89 | 0.124731 | 8524.91ms | 94653 | 1280 | 1.39145e+07 | 83590 | 0.135607 | 1(Win) | true |
| Jsonifier (two-stage) | 1061.55 | 0.290517 | 8956.44ms | 94653 | 30 | 1.83086e+06 | 85034.7 | 0.747012 | 2(Loss) | true |
| Glaze | 1044.43 | 0.267649 | 8935.08ms | 94653 | 1280 | 6.84931e+07 | 86427.8 | 1.46231 | 3(Loss) | true |
| simdjson (reflection) | 948.386 | 0.361774 | 5245.53ms | 94653 | 40 | 4.74279e+06 | 95180.8 | 0.125358 | 4(Loss) | true |
| simdjson (ondemand) | 729.258 | 0.839319 | 5622.05ms | 94653 | 160 | 1.72695e+08 | 123781 | 0.18778 | 5(Loss) | true |
