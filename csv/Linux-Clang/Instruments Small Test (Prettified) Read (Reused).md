
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3727.56 | 0.24464 | 209.583ms | 7932 | 4890 | 120525 | 2029.35 | 1.21246 | 0.655124 | 1(Win) | true |
| Jsonifier (two-stage) | 3437.2 | 0.326389 | 223.978ms | 7932 | 2560 | 132090 | 2200.79 | 0.224214 | 0.710962 | 2(Loss) | true |
| Glaze | 2069.67 | 0.207422 | 372.042ms | 7932 | 4890 | 281047 | 3654.95 | 0.0804078 | 1.18658 | 3(Loss) | true |
| simdjson (ondemand) | 995.654 | 0.122569 | 766.732ms | 7932 | 2560 | 221999 | 7597.56 | 0.111799 | 2.4771 | 4(Loss) | true |
