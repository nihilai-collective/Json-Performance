
----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 981.757 | 0.0988612 | 7993.82ms | 2251027 | 80 | 3.73849e+08 | 2.18664e+06 | 0.0269776 | 5.12472 | 27.5008 | 5.10873 | 0.01307 | 0.125558 | 0.000270754 | 1(Win) | true |
| simdjson (ondemand) | 861.31 | 0.0715379 | 8939.42ms | 2251027 | 160 | 5.08667e+08 | 2.49242e+06 | 0.123335 | 5.86994 | 30.3558 | 5.11946 | 0.01117 | 0.149617 | 0.000674903 | 2(Loss) | true |
