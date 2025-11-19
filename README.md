# PackingTape
## Silly automated ZIP file maker

### Usage:

`packt new`
- Generates a new manifest file (packt.toml) in the current directory
- Fails if one already exists
- By default it builds from the root dir and excludes itself from the package


`packt [optional manifest path]`
- Builds a package from a manifest
- Outputs to the same directory that contains the manifest
