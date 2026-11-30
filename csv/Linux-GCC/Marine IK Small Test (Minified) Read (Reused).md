
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1027.89 | 0.356481 | 511.376ms | 4604 | 640 | 148398 | 4271.57 | 0.110785 | 2.39292 | 1(Win) | true |
| Jsonifier (two-stage) | 887.587 | 0.0748037 | 609.309ms | 4604 | 30 | 410.786 | 4946.8 | 0.0195451 | 2.77316 | 2(Loss) | true |
| Glaze | 736.395 | 0.418351 | 687.88ms | 4604 | 320 | 199104 | 5962.44 | 0.445079 | 3.34644 | 3(Loss) | true |
| simdjson (reflection) | 698.882 | 0.208671 | 714.481ms | 4604 | 80 | 13749.2 | 6282.49 | 0.0328186 | 3.52691 | 4(Loss) | true |
| simdjson (ondemand) | 543.988 | 0.120549 | 901.067ms | 4604 | 2560 | 242358 | 8071.35 | 0.232969 | 4.53465 | 5(Loss) | true |
