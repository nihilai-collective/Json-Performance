
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15813.4 | 0.0866528 | 47.4766ms | 7376 | 320 | 47.5451 | 444.831 | 0.0463444 | 0.14677 | 1(Win) | true |
| Glaze | 4003.09 | 0.0738201 | 185.623ms | 7376 | 160 | 269.229 | 1757.22 | 0.00320098 | 0.608963 | 2(Loss) | true |
| simdjson (reflection) | 512.439 | 0.0594451 | 1373.27ms | 7376 | 30 | 1997.61 | 13727.1 | 0.384854 | 4.82105 | 3(Loss) | true |
