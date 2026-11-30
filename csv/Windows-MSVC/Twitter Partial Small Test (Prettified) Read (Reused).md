
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6519.99 | 0.186311 | 59.3118ms | 3808 | 4890 | 5266.07 | 556.994 | 0.635493 | 0.45086 | 1(Win) | true |
| Jsonifier (two-stage) | 6458.85 | 0.278597 | 59.5524ms | 3808 | 2560 | 6281.7 | 562.266 | 0.0695217 | 0.453606 | 2(Loss) | true |
| simdjson (ondemand) | 5345.88 | 0.16078 | 71.4363ms | 3808 | 4890 | 5833.46 | 679.325 | 0.0732186 | 0.553747 | 3(Loss) | true |
| Glaze | 3600.09 | 0.315154 | 103.678ms | 3808 | 80 | 808.544 | 1008.75 | 0.124069 | 0.818875 | 4(Loss) | true |
