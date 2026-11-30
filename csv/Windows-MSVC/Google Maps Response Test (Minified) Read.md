
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1116.06 | 0.125081 | 1017.22ms | 11812 | 30 | 4781.61 | 10093.3 | 0.0660066 | 2.21032 | 1(Win) | true |
| Jsonifier (two-stage) | 947.95 | 0.121602 | 1233.54ms | 11812 | 30 | 6264.37 | 11883.3 | 0.140056 | 2.60477 | 2(Loss) | true |
| Glaze | 737.444 | 0.343208 | 1519.7ms | 11812 | 640 | 1.75907e+06 | 15275.5 | 0.267687 | 3.34967 | 3(Loss) | true |
| simdjson (ondemand) | 559.973 | 0.12464 | 2016.67ms | 11812 | 4890 | 3.07423e+06 | 20116.7 | 0.15348 | 4.41442 | 4(Loss) | true |
