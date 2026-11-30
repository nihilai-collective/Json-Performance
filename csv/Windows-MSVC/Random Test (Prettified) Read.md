
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1082.41 | 0.791253 | 8045.63ms | 728486 | 80 | 2.06337e+09 | 641842 | 0.115426 | 2.28709 | 1(Win) | true |
| Jsonifier (two-stage) | 952.669 | 0.241289 | 9421.62ms | 728486 | 40 | 1.2385e+08 | 729255 | 0.159549 | 2.5987 | 2(Loss) | true |
| Glaze | 840.857 | 0.284092 | 5372.56ms | 728486 | 30 | 1.65286e+08 | 826227 | 0.0701494 | 2.94428 | 3(Loss) | true |
| simdjson (ondemand) | 716.341 | 0.135833 | 6341.26ms | 728486 | 80 | 1.38837e+08 | 969842 | 0.0620849 | 3.45606 | 4(Loss) | true |
