
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18835.9 | 0.0284296 | 1288.07ms | 108313 | 4890 | 11886.2 | 5483.97 | 0.00680956 | 0.269529 | 1.15916 | 0.148874 | 6.26526e-05 | 5.20532e-06 | 2.17313e-06 | 1(Win) | true |
| simdjson (reflection) | 15790.6 | 0.0687044 | 1389.55ms | 108313 | 2560 | 51709.7 | 6541.57 | 0.0350227 | 0.321817 | 1.44602 | 0.154755 | 6.50134e-05 | 6.68635e-06 | 2.89958e-06 | 2(Loss) | true |
| Glaze | 6501.65 | 0.0564849 | 2325.1ms | 108313 | 4890 | 393811 | 15887.5 | 0.278689 | 0.775592 | 2.97166 | 0.386768 | 0.000256541 | 1.07184e-05 | 6.82903e-06 | 3(Loss) | true |
