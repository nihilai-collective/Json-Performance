
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9782.75 | 0.226561 | 4643.88ms | 466906 | 640 | 6.80592e+06 | 45516.5 | 0.170069 | 0.252922 | 1(Win) | true |
| Jsonifier (two-stage) | 9572.2 | 0.309394 | 4588.85ms | 466906 | 160 | 3.3142e+06 | 46517.7 | 0.332981 | 0.258485 | 2(Loss) | true |
| simdjson (ondemand) | 7973.34 | 0.139982 | 5737.39ms | 466906 | 1280 | 7.82226e+06 | 55845.6 | 0.559001 | 0.310338 | 3(Loss) | true |
| simdjson (reflection) | 7862.2 | 0.221921 | 5795.75ms | 466906 | 160 | 2.52749e+06 | 56635.1 | 0.035555 | 0.314697 | 4(Loss) | true |
| Glaze | 3246.27 | 0.119827 | 7252.69ms | 466906 | 640 | 1.72894e+07 | 137165 | 0.0266999 | 0.762518 | 5(Loss) | true |
