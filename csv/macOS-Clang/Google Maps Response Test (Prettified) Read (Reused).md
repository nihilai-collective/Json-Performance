
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2628.16 | 1.1544 | 968.192ms | 25388 | 80 | 904807 | 9212.5 | 4.20732 | 1(Win) | true |
| Jsonifier (two-stage) | 2395.73 | 0.044265 | 1049.9ms | 25388 | 40 | 800.5 | 10106.2 | 0.379917 | 2(Loss) | true |
| simdjson (ondemand) | 1728.92 | 0.0938577 | 1519.66ms | 25388 | 40 | 6910.48 | 14004.1 | 0.0193433 | 3(Loss) | true |
| Glaze | 1617.15 | 0.318712 | 1601.94ms | 25388 | 2560 | 5.82898e+06 | 14971.9 | 0.858819 | 4(Loss) | true |
