
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5638.87 | 0.179454 | 5841.35ms | 631514 | 160 | 5.87771e+06 | 106805 | 0.0974688 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5633.98 | 0.0953063 | 5557.5ms | 631514 | 640 | 6.64293e+06 | 106898 | 0.308872 | 1(Tie) | true |
| simdjson (reflection) | 4820.85 | 0.184657 | 6616.65ms | 631514 | 80 | 4.25735e+06 | 124928 | 0.138511 | 3(Loss) | true |
| simdjson (ondemand) | 4653.8 | 0.0753473 | 6665.55ms | 631514 | 2560 | 2.43403e+07 | 129412 | 0.298853 | 4(Loss) | true |
| Glaze | 2769.04 | 0.342133 | 5312.36ms | 631514 | 320 | 1.77194e+08 | 217498 | 0.542148 | 5(Loss) | true |
