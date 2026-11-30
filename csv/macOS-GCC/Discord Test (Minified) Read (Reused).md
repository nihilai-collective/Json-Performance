
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2308.35 | 0.277662 | 2900.01ms | 56369 | 640 | 2.67605e+06 | 23288.4 | 0.19029 | 1(Win) | true |
| Glaze | 1855.42 | 0.166976 | 3471ms | 56369 | 4890 | 1.14448e+07 | 28973.3 | 0.0317091 | 2(Loss) | true |
| Jsonifier (two-stage) | 1456.61 | 0.256655 | 4346.5ms | 56369 | 4890 | 4.38735e+07 | 36905.9 | 1.2892 | 3(Loss) | true |
| simdjson (reflection) | 1189.61 | 0.359043 | 5152.1ms | 56369 | 640 | 1.68478e+07 | 45189.2 | 0.256922 | 4(Loss) | true |
| simdjson (ondemand) | 964.194 | 0.543902 | 5723.24ms | 56369 | 640 | 5.88536e+07 | 55754 | 0.0567097 | 5(Loss) | true |
