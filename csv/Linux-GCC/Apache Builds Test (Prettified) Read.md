
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1972.44 | 0.0629999 | 6773.92ms | 124597 | 640 | 921861 | 60242.5 | 0.0941088 | 2.56024 | 11.2899 | 2.14718 | 0.00764653 | 1.34057e-05 | 8.86608e-06 | 1(Win) | true |
| simdjson (ondemand) | 1639.7 | 0.0273413 | 8000.6ms | 124597 | 2560 | 1.00499e+06 | 72467.4 | 0.0960505 | 3.08311 | 12.3789 | 2.37142 | 0.00795142 | 2.95076e-05 | 2.25446e-05 | 2(Loss) | true |
