
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 843.955 | 0.119066 | 696.941ms | 5094 | 80 | 3757.91 | 5756.25 | 0.496975 | 2.91842 | 1(Win) | true |
| Glaze | 735.694 | 0.162174 | 785.953ms | 5094 | 4890 | 560787 | 6603.31 | 0.0580516 | 3.34959 | 2(Loss) | true |
| Jsonifier | 631.458 | 0.151806 | 597.31ms | 5094 | 30 | 4091.95 | 7693.33 | 0.566449 | 3.90153 | 3(Loss) | true |
| simdjson (ondemand) | 557.209 | 0.219516 | 1022.68ms | 5094 | 2560 | 937677 | 8718.48 | 0.146296 | 4.42785 | 4(Loss) | true |
