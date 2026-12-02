# tSIP-plugin-g729-bc
[http://tomeko.net/software/SIPclient/g729_bc/](http://tomeko.net/software/SIPclient/g729_bc/)

tSIP softphone G.729 codec plugin, based on [bcg729](https://github.com/BelledonneCommunications/bcg729) 1.1.2.

See [CHANGELOG](CHANGELOG.md) for version history.

Built with Code::Blocks 16 (version matters).

Project expects [tSIP](https://github.com/tomek-o/tSIP) sources in a sibling directory (headers from `../tSIP/re/include` and `../tSIP/baresip/include` are used):
```
tSIP_git/
  tSIP/
  tSIP-plugin-g729-bc/
```

Installation: copy g729.dll to tSIP/modules folder or use copy_to_tsip.bat, restart tSIP, enable G.729 in tSIP Settings/Codecs.

If you are distributing this plugin with tSIP then according to some interpretations you might need to relicense tSIP to GPL v3, but IANAL. You could also request proprietary license from Belledonne Communications.
