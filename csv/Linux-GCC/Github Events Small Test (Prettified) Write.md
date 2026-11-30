
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17014.9 | 0.340292 | 19.0951ms | 2866 | 80 | 23.9049 | 160.637 | 0.0856698 | 0.120734 | 1(Win) | true |
| Glaze | 4467.11 | 0.464836 | 63.9802ms | 2866 | 4890 | 39555.6 | 611.857 | 0.422697 | 0.529199 | 2(Loss) | true |
| simdjson (reflection) | 580.476 | 0.129789 | 484.071ms | 2866 | 40 | 1493.89 | 4708.6 | 0.130428 | 4.23948 | 3(Loss) | true |
