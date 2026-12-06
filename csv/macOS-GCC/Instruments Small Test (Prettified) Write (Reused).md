
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18999.3 | 1.54392 | 50.0739ms | 9249 | 4890 | 251231 | 464.255 | 0.119736 | 1(Win) | true |
| Glaze | 2597.09 | 0.226318 | 344.679ms | 9249 | 4890 | 288910 | 3396.32 | 0.0288753 | 2(Loss) | true |
| simdjson (reflection) | 342.806 | 0.235186 | 2593.13ms | 9249 | 320 | 1.17184e+06 | 25730.4 | 0.245022 | 3(Loss) | true |
