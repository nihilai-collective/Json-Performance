
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16530.2 | 3.72504 | 59.2202ms | 9249 | 640 | 252857 | 533.6 | 0.149701 | 1(Win) | true |
| Glaze | 2406.83 | 0.391275 | 372.666ms | 9249 | 1280 | 263194 | 3664.8 | 0.951351 | 2(Loss) | true |
| simdjson (reflection) | 344.529 | 0.115522 | 2583.05ms | 9249 | 2560 | 2.23926e+06 | 25601.7 | 0.0950057 | 3(Loss) | true |
