
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2695.72 | 0.163527 | 902.56ms | 4669 | 30 | 218.875 | 1651.77 | 0.0907295 | 1.92375 | 7.48469 | 1.48169 | 0.00110659 | 0 | 0 | 1(Win) | true |
| Glaze | 2304.7 | 0.17735 | 935.543ms | 4669 | 4890 | 57410.1 | 1932.01 | 0.20888 | 2.24166 | 9.35875 | 1.63097 | 0.000791278 | 3.5784e-05 | 5.43111e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2039.45 | 0.276146 | 957.966ms | 4669 | 1280 | 46527.3 | 2183.29 | 0.186707 | 2.52654 | 10.913 | 1.84279 | 0.00109465 | 3.61426e-05 | 3.17921e-06 | 3(Loss) | true |
| simdjson (ondemand) | 672.858 | 0.187678 | 1418.59ms | 4669 | 2560 | 394883 | 6617.6 | 0.462365 | 7.49354 | 30.8385 | 4.34761 | 0.00224277 | 6.58432e-05 | 1.8406e-05 | 4(Loss) | true |
