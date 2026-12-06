
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5739.38 | 0.111054 | 5586.88ms | 631514 | 320 | 4.34567e+06 | 104934 | 0.17656 | 1(Win) | true |
| Jsonifier (two-stage) | 5003.54 | 0.375963 | 6105.82ms | 631514 | 640 | 1.31063e+08 | 120366 | 0.225821 | 2(Loss) | true |
| simdjson (reflection) | 4862.26 | 0.149343 | 6482.64ms | 631514 | 160 | 5.47497e+06 | 123864 | 0.0813134 | 3(Loss) | true |
| simdjson (ondemand) | 4766.36 | 0.130949 | 6614.69ms | 631514 | 320 | 8.76088e+06 | 126356 | 0.00949788 | 4(Loss) | true |
| Glaze | 3118.33 | 0.22832 | 5047.51ms | 631514 | 30 | 5.83353e+06 | 193135 | 0.00441852 | 5(Loss) | true |
