
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2006.76 | 0.0702221 | 623.62ms | 11812 | 40 | 621.533 | 5613.43 | 0.0173661 | 1.22785 | 1(Win) | true |
| Glaze | 1873.94 | 0.199479 | 652.002ms | 11812 | 2560 | 368103 | 6011.28 | 0.00403522 | 1.31548 | 2(Loss) | true |
| Jsonifier (two-stage) | 1794.35 | 0.269009 | 664.599ms | 11812 | 640 | 182536 | 6277.94 | 0.0754698 | 1.37352 | 3(Loss) | true |
| simdjson (reflection) | 1593.22 | 0.0747024 | 801.791ms | 11812 | 40 | 1115.89 | 7070.45 | 0.282304 | 1.54828 | 4(Loss) | true |
| simdjson (ondemand) | 1248.86 | 0.121145 | 957.231ms | 11812 | 30 | 3582.2 | 9020.07 | 0.168598 | 1.97633 | 5(Loss) | true |
