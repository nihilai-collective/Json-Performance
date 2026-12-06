
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7712.83 | 0.53074 | 5931ms | 466906 | 160 | 1.50216e+07 | 57731.9 | 0.132982 | 0.320837 | 1(Win) | true |
| Jsonifier (two-stage) | 7578.63 | 0.231525 | 6028.76ms | 466906 | 640 | 1.18428e+07 | 58754.2 | 0.488787 | 0.326517 | 2(Loss) | true |
| simdjson (ondemand) | 3256.41 | 0.169096 | 7157.24ms | 466906 | 320 | 1.71079e+07 | 136738 | 0.449335 | 0.760099 | 3(Loss) | true |
| Glaze | 2711.54 | 0.208059 | 8438.8ms | 466906 | 2560 | 2.98842e+08 | 164215 | 0.237546 | 0.912909 | 4(Loss) | true |
