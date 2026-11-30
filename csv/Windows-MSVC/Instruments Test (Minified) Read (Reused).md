
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1717.23 | 0.127833 | 6434.79ms | 108313 | 1280 | 7.56833e+06 | 60152.3 | 0.978322 | 1.4411 | 1(Win) | true |
| Jsonifier (two-stage) | 1197.71 | 0.357728 | 9350.49ms | 108313 | 160 | 1.52295e+07 | 86244.4 | 0.2521 | 2.06639 | 2(Loss) | true |
| Glaze | 1040.78 | 0.106819 | 5423.03ms | 108313 | 1280 | 1.43865e+07 | 99248.4 | 0.310158 | 2.37809 | 3(Loss) | true |
| simdjson (ondemand) | 832.602 | 0.61776 | 6516.02ms | 108313 | 30 | 1.76217e+07 | 124063 | 0.289335 | 2.97265 | 4(Loss) | true |
