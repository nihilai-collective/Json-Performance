
----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15312.9 | 4.63952 | 30.827ms | 4300 | 1280 | 197596 | 267.8 | 0.667656 | 1(Win) | true |
| Glaze | 3639.1 | 0.446942 | 118.112ms | 4300 | 4890 | 124040 | 1126.87 | 0.550653 | 2(Loss) | true |
| simdjson (reflection) | 422.798 | 0.559494 | 1068.04ms | 4300 | 80 | 235587 | 9699.2 | 0.231481 | 3(Loss) | true |
