
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3543.13 | 0.337223 | 723.867ms | 25388 | 320 | 169929 | 6833.48 | 0.0833451 | 0.696038 | 1(Win) | true |
| Jsonifier (two-stage) | 3403.22 | 0.0972189 | 752.579ms | 25388 | 4890 | 233930 | 7114.39 | 0.0698309 | 0.724651 | 2(Loss) | true |
| simdjson (reflection) | 3117.93 | 0.0492191 | 823.61ms | 25388 | 30 | 438.24 | 7765.37 | 0.0338998 | 0.791256 | 3(Loss) | true |
| Glaze | 2628.68 | 0.0573413 | 967.525ms | 25388 | 40 | 1115.77 | 9210.65 | 0.27411 | 0.939201 | 4(Loss) | true |
| simdjson (ondemand) | 2613.08 | 0.126172 | 967.943ms | 25388 | 2560 | 349877 | 9265.63 | 0.176652 | 0.944825 | 5(Loss) | true |
