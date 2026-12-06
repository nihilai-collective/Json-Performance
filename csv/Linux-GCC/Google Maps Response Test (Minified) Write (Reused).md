
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16896.6 | 0.0758655 | 69.6371ms | 11812 | 640 | 163.726 | 666.691 | 0.103951 | 0.140695 | 1(Win) | true |
| simdjson (reflection) | 12042.6 | 0.0274826 | 98.302ms | 11812 | 640 | 42.2965 | 935.416 | 0.0100213 | 0.19981 | 2(Loss) | true |
| Glaze | 4158.48 | 0.156827 | 274.492ms | 11812 | 40 | 721.907 | 2708.88 | 0.0298491 | 0.589576 | 3(Loss) | true |
