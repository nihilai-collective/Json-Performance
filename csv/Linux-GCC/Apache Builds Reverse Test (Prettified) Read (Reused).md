
----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1874.66 | 0.0387613 | 8313.42ms | 124597 | 640 | 386320 | 63384.9 | 0.0382092 | 2.70551 | 13.3406 | 2.55849 | 0.00510038 | 6.50848e-06 | 3.63672e-06 | 1(Win) | true |
| simdjson (ondemand) | 1069.27 | 0.0350954 | 6725.95ms | 124597 | 1280 | 1.94693e+06 | 111127 | 0.114376 | 4.72735 | 23.1833 | 4.68873 | 0.00759675 | 9.64359e-06 | 4.72147e-06 | 2(Loss) | true |
