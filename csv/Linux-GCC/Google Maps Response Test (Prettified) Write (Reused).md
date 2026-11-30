
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 31016.4 | 0.0946617 | 101.109ms | 31235 | 320 | 264.485 | 960.397 | 0.0576266 | 0.077554 | 1(Win) | true |
| Glaze | 5998.9 | 0.109547 | 501.629ms | 31235 | 4890 | 144694 | 4965.58 | 0.0402982 | 0.410459 | 2(Loss) | true |
| simdjson (reflection) | 548.377 | 0.116174 | 5406.16ms | 31235 | 2560 | 1.01948e+07 | 54320.3 | 1.15485 | 4.51247 | 3(Loss) | true |
