
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2460.14 | 0.0375164 | 1082.65ms | 9378 | 4890 | 9096.03 | 3635.39 | 0.00243686 | 2.1099 | 9.43954 | 1.64683 | 0.00108804 | 2.05415e-05 | 4.07777e-06 | 1(Win) | true |
| simdjson (ondemand) | 2152.81 | 0.0752883 | 1135.06ms | 9378 | 1280 | 12522.1 | 4154.37 | 0.0161137 | 2.38863 | 10.083 | 1.66731 | 0.00154159 | 2.99071e-05 | 1.13297e-05 | 2(Loss) | true |
