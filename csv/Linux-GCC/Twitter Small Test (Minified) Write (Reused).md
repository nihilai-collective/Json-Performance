
----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13453.3 | 0.0907947 | 23.5583ms | 2963 | 1280 | 46.5519 | 210.041 | 0.124386 | 0.160567 | 1(Win) | true |
| simdjson (reflection) | 8377.47 | 0.900208 | 35.7956ms | 2963 | 2560 | 23602.8 | 337.302 | 0.0211975 | 0.269655 | 2(Loss) | true |
| Glaze | 7163.29 | 0.139212 | 42.8769ms | 2963 | 80 | 24.1259 | 394.475 | 0.0316977 | 0.322743 | 3(Loss) | true |
