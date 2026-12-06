
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2527.87 | 0.67354 | 4057.64ms | 108313 | 320 | 2.42398e+07 | 40862.6 | 0.206551 | 1(Win) | true |
| Glaze | 1676.53 | 0.282602 | 7507.48ms | 108313 | 160 | 4.85075e+06 | 61612.4 | 0.261027 | 2(Loss) | true |
| Jsonifier (two-stage) | 1604.95 | 0.822203 | 6362.03ms | 108313 | 320 | 8.96075e+07 | 64360.3 | 0.0349814 | 3(Loss) | true |
| simdjson (ondemand) | 715.163 | 0.0420491 | 7877.87ms | 108313 | 2560 | 9.44288e+06 | 144436 | 1.11327 | 4(Loss) | true |
