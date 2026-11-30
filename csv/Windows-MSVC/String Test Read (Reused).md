
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1070.87 | 0.28581 | 472.38ms | 4215 | 2560 | 294656 | 3753.71 | 0.1908 | 2.29554 | 1(Win) | true |
| Glaze | 861.406 | 0.336658 | 561.109ms | 4215 | 1280 | 315913 | 4666.48 | 0.0251189 | 2.85706 | 2(Loss) | true |
| simdjson (ondemand) | 542.395 | 0.223666 | 836.307ms | 4215 | 2560 | 703402 | 7411.09 | 0.619445 | 4.54865 | 3(Loss) | true |
