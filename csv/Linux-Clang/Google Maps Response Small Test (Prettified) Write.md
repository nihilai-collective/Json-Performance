
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16709.6 | 0.176372 | 798.265ms | 11521 | 4890 | 6576.84 | 657.545 | 0.156758 | 0.320443 | 1.49562 | 0.248676 | 9.90633e-05 | 1.11116e-05 | 2.39626e-06 | 1(Win) | true |
| Glaze | 4675.52 | 0.184008 | 979.078ms | 11521 | 1280 | 23933.4 | 2349.96 | 0.392344 | 1.08237 | 3.86425 | 0.686746 | 0.00112763 | 2.78025e-05 | 1.2206e-05 | 2(Loss) | true |
