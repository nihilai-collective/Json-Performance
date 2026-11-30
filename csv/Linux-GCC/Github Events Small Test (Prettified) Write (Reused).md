
----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18918.4 | 0.402387 | 16.8813ms | 2866 | 80 | 27.0373 | 144.475 | 0.017301 | 0.106669 | 1(Win) | true |
| Glaze | 5173.63 | 0.149751 | 55.2604ms | 2866 | 40 | 25.0359 | 528.3 | 0.15749 | 0.452669 | 2(Loss) | true |
| simdjson (reflection) | 563.006 | 0.375718 | 511.27ms | 2866 | 1280 | 425854 | 4854.71 | 0.050457 | 4.37194 | 3(Loss) | true |
