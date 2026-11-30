
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2215.72 | 0.1105 | 5900.93ms | 466906 | 640 | 3.15596e+07 | 200963 | 0.0566782 | 1.11713 | 1(Win) | true |
| Glaze | 1972.3 | 0.0706885 | 6569.5ms | 466906 | 1280 | 3.26003e+07 | 225765 | 0.816126 | 1.2551 | 2(Loss) | true |
| Jsonifier (two-stage) | 1893.36 | 0.258281 | 6877.89ms | 466906 | 80 | 2.95167e+07 | 235178 | 0.105675 | 1.3074 | 3(Loss) | true |
| simdjson (ondemand) | 951.997 | 0.163813 | 6312.47ms | 466906 | 320 | 1.87861e+08 | 467728 | 0.100482 | 2.60042 | 4(Loss) | true |
