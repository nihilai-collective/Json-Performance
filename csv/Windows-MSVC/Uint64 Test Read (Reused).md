
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1390.66 | 0.342354 | 86.4303ms | 1213 | 4890 | 39658.9 | 831.84 | 0.0945549 | 1.72509 | 1(Win) | true |
| Glaze | 412.501 | 0.0437802 | 286.1ms | 1213 | 320 | 482.367 | 2804.38 | 0.0222816 | 5.90713 | 2(Loss) | true |
| simdjson (ondemand) | 309.859 | 0.234476 | 397.836ms | 1213 | 30 | 2298.85 | 3733.33 | 0.0892061 | 7.91772 | 3(Loss) | true |
