
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9998.56 | 0.0589878 | 6082.17ms | 631514 | 4890 | 6.17341e+06 | 60234.6 | 0.067916 | 0.247484 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9977.64 | 0.119002 | 6146.95ms | 631514 | 1280 | 6.6043e+06 | 60360.9 | 0.178898 | 0.248 | 1(Tie) | true |
| simdjson (reflection) | 8749.26 | 0.697179 | 6938.86ms | 631514 | 30 | 6.90929e+06 | 68835.4 | 0.0722459 | 0.282808 | 3(Loss) | true |
| simdjson (ondemand) | 8594.27 | 0.346557 | 7012.81ms | 631514 | 160 | 9.43666e+06 | 70076.8 | 0.0199741 | 0.287954 | 4(Loss) | true |
| Glaze | 3799.28 | 0.0684045 | 8191.69ms | 631514 | 1280 | 1.50502e+07 | 158519 | 0.129089 | 0.651539 | 5(Loss) | true |
