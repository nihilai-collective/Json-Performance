
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2548.39 | 0.0536692 | 6871.59ms | 183677 | 2560 | 3.48391e+06 | 68736.6 | 0.0364977 | 1.19225 | 1(Win) | true |
| Jsonifier (two-stage) | 2329.19 | 0.0623446 | 7539.62ms | 183677 | 1280 | 2.8139e+06 | 75205.6 | 0.0116361 | 1.30447 | 2(Loss) | true |
| Glaze | 1858.41 | 0.0684704 | 9443.66ms | 183677 | 2560 | 1.06629e+07 | 94257 | 0.0617875 | 1.63504 | 3(Loss) | true |
| simdjson (ondemand) | 1502.5 | 0.0882811 | 5982.59ms | 183677 | 640 | 6.77945e+06 | 116584 | 0.192755 | 2.02239 | 4(Loss) | true |
