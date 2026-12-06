
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 969.776 | 0.0427358 | 1267.58ms | 4630 | 2560 | 9692.65 | 4553.13 | 0.0763915 | 5.33207 | 26.0527 | 5.03715 | 0.00042606 | 8.62244e-05 | 3.67846e-05 | 1(Win) | true |
| simdjson (ondemand) | 872.818 | 0.106449 | 1317.18ms | 4630 | 80 | 2319.98 | 5058.91 | 0.0654357 | 5.95198 | 28.2404 | 4.71749 | 0.00087473 | 5.66955e-05 | 1.34989e-05 | 2(Loss) | true |
