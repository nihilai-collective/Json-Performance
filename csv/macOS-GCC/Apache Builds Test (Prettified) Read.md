
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1247.8 | 0.139419 | 5096.95ms | 124597 | 2560 | 4.51242e+07 | 95227.3 | 0.150884 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1195.14 | 0.142929 | 5131.99ms | 124597 | 2560 | 5.16964e+07 | 99423.4 | 1.01451 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1192.7 | 0.841491 | 5313.63ms | 124597 | 30 | 2.10849e+07 | 99626.7 | 0.417946 | 2(Tie) | true |
| simdjson (reflection) | 1160.69 | 0.129326 | 5499.17ms | 124597 | 30 | 525870 | 102374 | 0.249439 | 4(Loss) | true |
| simdjson (ondemand) | 979.662 | 0.181244 | 6064.53ms | 124597 | 2560 | 1.23717e+08 | 121292 | 0.305153 | 5(Loss) | true |
