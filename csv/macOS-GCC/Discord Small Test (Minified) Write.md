
----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 10614 | 2.07869 | 49.0161ms | 4857 | 4890 | 402406 | 436.404 | 5.04698 | -(Win) | false |
| simdjson (reflection) | 8574.59 | 1.83469 | 57.493ms | 4857 | 2560 | 251463 | 540.2 | 3.88462 | 2(Loss) | true |
| Glaze | 2498.25 | 0.524971 | 192.054ms | 4857 | 2560 | 242536 | 1854.1 | 0.02696 | 3(Loss) | true |
