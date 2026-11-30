
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14283.2 | 0.0888245 | 83.0328ms | 11812 | 80 | 39.2601 | 788.675 | 0.0253654 | 0.167174 | 1(Win) | true |
| simdjson (reflection) | 11397.3 | 0.0692487 | 101.532ms | 11812 | 640 | 299.808 | 988.372 | 0.107616 | 0.211334 | 2(Loss) | true |
| Glaze | 4283.93 | 0.334397 | 267.979ms | 11812 | 160 | 12371.1 | 2629.55 | 0.0161598 | 0.571892 | 3(Loss) | true |
