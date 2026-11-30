
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2189.1 | 0.0870173 | 4719.73ms | 108313 | 4890 | 8.24425e+06 | 47186.3 | 0.131393 | 1.38766 | 1(Win) | true |
| Jsonifier (two-stage) | 1441.92 | 0.0771507 | 7172.31ms | 108313 | 1280 | 3.90993e+06 | 71637.3 | 0.00785143 | 2.10719 | 2(Loss) | true |
| Glaze | 1423.55 | 0.0558696 | 7256.56ms | 108313 | 2560 | 4.20735e+06 | 72561.9 | 0.0407352 | 2.13432 | 3(Loss) | true |
| simdjson (ondemand) | 923.548 | 0.116507 | 5734.49ms | 108313 | 320 | 5.43372e+06 | 111846 | 0.0558491 | 3.29017 | 4(Loss) | true |
