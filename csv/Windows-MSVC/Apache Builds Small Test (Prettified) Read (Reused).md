
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1618.61 | 0.296735 | 230.643ms | 3370 | 2560 | 88869.9 | 1985.59 | 0.12015 | 1.50585 | 1(Win) | true |
| Jsonifier (two-stage) | 1569.66 | 0.274403 | 238.421ms | 3370 | 80 | 2525.32 | 2047.5 | 0.243605 | 1.55643 | 2(Loss) | true |
| simdjson (ondemand) | 1285.55 | 0.191785 | 293.138ms | 3370 | 30 | 689.655 | 2500 | 0.133156 | 1.90332 | 3(Loss) | true |
| Glaze | 902.776 | 0.255539 | 230.285ms | 3370 | 30 | 2482.76 | 3560 | 0.470367 | 2.7057 | 4(Loss) | true |
