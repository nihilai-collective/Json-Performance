
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12894 | 0.111283 | 3524.16ms | 475954 | 1280 | 1.96435e+06 | 35202.8 | 0.133339 | 0.191832 | 1(Win) | true |
| simdjson (reflection) | 10069.1 | 0.13184 | 4540.44ms | 475954 | 1280 | 4.5212e+06 | 45079 | 0.0736998 | 0.245707 | 2(Loss) | true |
| Glaze | 6142.16 | 0.233999 | 7478.57ms | 475954 | 160 | 4.7845e+06 | 73899.9 | 0.125553 | 0.402895 | 3(Loss) | true |
