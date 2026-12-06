
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7720.66 | 0.126274 | 38.5926ms | 2889 | 160 | 32.4886 | 356.856 | 0.0192617 | 0.296426 | 1(Win) | true |
| Jsonifier | 7667.68 | 0.0833025 | 38.9171ms | 2889 | 320 | 28.6704 | 359.322 | 0.0443741 | 0.299064 | 2(Loss) | true |
| simdjson (reflection) | 7053.07 | 0.175086 | 41.8603ms | 2889 | 30 | 14.0333 | 390.633 | 0.196648 | 0.327253 | 3(Loss) | true |
| simdjson (ondemand) | 6955.35 | 0.0851596 | 42.491ms | 2889 | 320 | 36.4146 | 396.122 | 0.086064 | 0.331329 | 4(Loss) | true |
| Glaze | 3207.83 | 0.166367 | 88.6465ms | 2889 | 80 | 163.342 | 858.888 | 0.191018 | 0.748814 | 5(Loss) | true |
