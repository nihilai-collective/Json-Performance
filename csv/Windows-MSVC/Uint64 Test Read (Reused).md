
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1154.19 | 0.349613 | 103.888ms | 1213 | 4890 | 60041.9 | 1002.27 | 0.113584 | 2.07847 | 1(Win) | true |
| Glaze | 347.389 | 0.255544 | 342.142ms | 1213 | 30 | 2172.41 | 3330 | 0.1002 | 7.00478 | 2(Loss) | true |
| simdjson (ondemand) | 262.092 | 0.0877828 | 454.992ms | 1213 | 80 | 1200.95 | 4413.75 | 0.198638 | 9.38427 | 3(Loss) | true |
