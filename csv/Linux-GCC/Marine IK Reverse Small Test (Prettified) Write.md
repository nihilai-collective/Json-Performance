
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9309.37 | 0.0894529 | 259.957ms | 24893 | 40 | 208.144 | 2550.1 | 0.172245 | 0.263099 | 1(Win) | true |
| Glaze | 3738.86 | 0.282892 | 632.852ms | 24579 | 640 | 201313 | 6269.38 | 0.0495709 | 0.659447 | 2(Loss) | true |
| simdjson (reflection) | 533.721 | 0.218284 | 4398.69ms | 24893 | 320 | 3.0166e+06 | 44479.8 | 0.806935 | 4.6359 | 3(Loss) | true |
