
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9644.1 | 0.0819442 | 4643.73ms | 466906 | 2560 | 3.66448e+06 | 46170.8 | 0.339176 | 0.256536 | 1(Win) | true |
| Jsonifier (two-stage) | 9597.85 | 0.188323 | 4629.48ms | 466906 | 2560 | 1.95416e+07 | 46393.3 | 0.185966 | 0.257779 | 2(Loss) | true |
| simdjson (ondemand) | 7843.03 | 0.0618957 | 5723.65ms | 466906 | 2560 | 3.1612e+06 | 56773.5 | 0.295465 | 0.31547 | 3(Loss) | true |
| simdjson (reflection) | 7691.92 | 0.170672 | 5780.43ms | 466906 | 2560 | 2.49892e+07 | 57888.8 | 0.0440481 | 0.321672 | 4(Loss) | true |
| Glaze | 3043.05 | 0.116243 | 7456.86ms | 466906 | 320 | 9.25822e+06 | 146326 | 0.0381807 | 0.813442 | 5(Loss) | true |
