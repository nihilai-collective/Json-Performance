
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1101.63 | 0.11539 | 441.805ms | 4857 | 320 | 7532.82 | 4204.69 | 0.111359 | 2.22841 | 1(Win) | true |
| Jsonifier (two-stage) | 870.522 | 0.237491 | 533.898ms | 4857 | 4890 | 780870 | 5320.94 | 0.29753 | 2.82687 | 2(Loss) | true |
| Glaze | 785.157 | 0.325093 | 597.892ms | 4857 | 2560 | 941625 | 5899.45 | 0.503327 | 3.13542 | 3(Loss) | true |
| simdjson (ondemand) | 603.124 | 0.138444 | 803.596ms | 4857 | 160 | 18088.1 | 7680 | 0.146699 | 4.08341 | 4(Loss) | true |
